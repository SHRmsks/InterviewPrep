#include "engine.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iterator>

using namespace std;

namespace interviewprep {

// ── Small helpers ─────────────────────────────────────────────────────────

static Json failure(const string& message) {
  return Json::object().set("ok", false).set("error", message);
}

static const char* levelName(int level) {
  return level == 1 ? "Easy" : level == 3 ? "Hard" : "Medium";
}

static string capitalized(const char* text) {
  string s(text);
  if (!s.empty()) s[0] = static_cast<char>(s[0] - 'a' + 'A');
  return s;
}

// "Red, check 2 of 2". Used wherever a problem's position is put into words.
static string describe(const ProblemState& s, const Schedule& schedule) {
  if (s.track == Track::New) return "New";
  if (s.track == Track::Retired) return "Retired";
  return capitalized(trackName(s.track)) + ", check " + to_string(s.step + 1) + " of " +
         to_string(checkCount(schedule, s.track));
}

// "7d", or "10-20d" for a gap with extra days.
static string gapText(const Gap& gap) {
  if (gap.spread <= 0) return to_string(gap.base) + "d";
  return to_string(gap.base) + "-" + to_string(gap.base + gap.spread) + "d";
}

static string nextCheck(const ProblemState& s, int today) {
  if (s.track == Track::New) return "Not started";
  if (s.track == Track::Retired) return "Gone for good";
  const int days = s.due - today;
  if (days <= 0) return "Due now";
  if (days == 1) return "Next check tomorrow";
  return "Next check in " + to_string(days) + " days";
}

static uint64_t mixSeed(uint64_t a, uint64_t b) {
  return (a * 0x9E3779B97F4A7C15ull) ^ (b + 0xD1B54A32D192ED03ull + (a << 6) + (a >> 2));
}

// ── Loading and saving ────────────────────────────────────────────────────

int Engine::loadResources(string_view json, string* error) {
  int count = resources_.load(json, error);
  resourcesLoaded_ = count >= 0;
  if (resourcesLoaded_) rebuild();
  return count;
}

bool Engine::loadState(string_view json, string* error) {
  string parseError;
  Json root = Json::parse(json, &parseError);
  if (!root.isObject()) {
    if (error) *error = "state is not valid JSON: " + parseError;
    return false;
  }

  const Json& s = root["settings"];
  settings_ = Settings();
  settings_.codeCap = s["codeCap"].asInt(CODE_CAP);
  settings_.codeNew = s["codeNew"].asInt(CODE_NEW);
  settings_.codeReviews = s["codeReviews"].asInt(CODE_REVIEWS);
  if (s["section"].asStr() == SECTION_CODE || s["section"].asStr() == SECTION_TOP150) settings_.section = s["section"].asStr();
  settings_.company = s["company"].asStr();
  settings_.premium = s["premium"].asBool(false);
  // An unreadable date is dropped rather than refusing your whole history.
  settings_.interviewDate = dateFromNow(s["interviewDate"].asStr()) >= 0 ? s["interviewDate"].asStr().substr(0, 10) : "";
  if (s.has("clock")) {
    settings_.clock = s["clock"].asStr() == "calendar" ? ClockMode::CalendarDays : ClockMode::StudyDays;
  }
  events_.clear();
  for (const Json& j : root["events"].items()) {
    Event e;
    e.id = j["id"].asStr();
    e.date = parseDate(j["d"].asStr());
    if (e.id.empty() || e.date < 0 || !parseClick(j["g"].asStr(), &e.click)) continue;
    for (const Json& g : j["gaps"].items()) e.gaps.push_back(g.asStr());
    e.bug = j["bug"].asStr();
    e.secs = j["s"].asInt();
    e.hinted = j["h"].asInt() != 0;
    e.mock = j["m"].asInt() != 0;
    events_.push_back(move(e));
  }

  hidden_.clear();
  for (const Json& h : root["hidden"].items()) hidden_.insert(h.asStr());

  plan_ = Plan();
  const Json& p = root["plan"];
  if (p.isObject()) {
    auto readLane = [](const Json& lane, const Json& items, LanePlan& out) {
      out.date = parseDate(lane["date"].asStr());
      out.pulls = lane["pulls"].asInt();
      for (const Json& j : items.items()) out.items.push_back({j["id"].asStr(), j["slot"].asStr(), j["why"].asStr()});
    };
    // Before version 3 there was one queue of problems, with its date and pulls beside it.
    if (p["code"].isArray()) readLane(p, p["code"], plan_.code);
    else readLane(p["code"], p["code"]["items"], plan_.code);
    readLane(p["top150"], p["top150"]["items"], plan_.top150);
  }

  if (resourcesLoaded_) rebuild();
  return true;
}

string Engine::saveState() {
  Json s = Json::object();
  s.set("codeCap", settings_.codeCap).set("codeNew", settings_.codeNew).set("codeReviews", settings_.codeReviews);
  s.set("section", settings_.section);
  s.set("clock", settings_.clock == ClockMode::CalendarDays ? "calendar" : "study");
  s.set("company", settings_.company).set("premium", settings_.premium);
  s.set("interviewDate", settings_.interviewDate);

  Json events = Json::array();
  for (const Event& e : events_) {
    Json j = Json::object();
    j.set("id", e.id).set("g", clickName(e.click)).set("d", formatDate(e.date));
    if (!e.gaps.empty()) {
      Json gaps = Json::array();
      for (const auto& g : e.gaps) gaps.push(g);
      j.set("gaps", gaps);
    }
    if (!e.bug.empty()) j.set("bug", e.bug);
    if (e.secs) j.set("s", e.secs);
    if (e.hinted) j.set("h", 1);
    if (e.mock) j.set("m", 1);
    events.push(move(j));
  }

  Json hidden = Json::array();
  for (const auto& h : hidden_) hidden.push(h);

  Json root = Json::object();
  root.set("v", STATE_VERSION).set("settings", s).set("events", events).set("hidden", hidden);
  // A queue waiting to be rebuilt is kept too, with no date, so its new problems aren't lost.
  auto writeLane = [](const LanePlan& lane) {
    Json list = Json::array();
    for (const auto& i : lane.items) list.push(Json::object().set("id", i.id).set("slot", i.slot).set("why", i.why));
    return Json::object().set("date", lane.date >= 0 ? formatDate(lane.date) : string()).set("pulls", lane.pulls)
        .set("items", list);
  };
  root.set("plan", Json::object().set("code", writeLane(plan_.code)).set("top150", writeLane(plan_.top150)));
  dirty_ = false;
  return root.dump();
}

/*
── Replay ────────────────────────────────────────────────────────────────
Every problem's state is computed here from the click log. Nothing else
writes it. A reset of the Top Interview 150 is a line in the same log: it
grades nothing, and every problem counts as not gone over from there on.
*/

void Engine::rebuild() {
  stable_sort(events_.begin(), events_.end(),
                   [](const Event& a, const Event& b) { return a.date < b.date; });
  clock_ = Clock(settings_.clock);
  for (const Event& e : events_) {
    if (e.id != TOP150_RESET_ID) clock_.markActive(e.date);   // a reset is not practice
  }

  states_.assign(resources_.questions().size(), ProblemState());
  goneOver_.assign(resources_.questions().size(), 0);
  gradedAsNew_.assign(resources_.questions().size(), 0);
  pass_ = 1;
  for (const Event& e : events_) {
    if (e.id == TOP150_RESET_ID) {
      fill(goneOver_.begin(), goneOver_.end(), 0);
      ++pass_;
      continue;
    }
    const int i = resources_.indexOf(e.id);
    if (i < 0) continue;
    const Schedule& schedule = PROBLEM_SCHEDULE;
    const int day = clock_.day(e.date);
    /*
    New when it was graded: never graded before, or in a later pass over the Top
    Interview 150, not yet in that pass and with no check due. A check that was
    due is a review however the pass stands.
    */
    gradedAsNew_[i] = freshIn(laneOf(i), i) && !isDue(states_[i], day);
    states_[i] = applyClick(states_[i], effectiveClick(states_[i], e, day, schedule), day, schedule, seedOf(e.id));
    states_[i].lastClick = e.click;
    states_[i].lastDate = e.date;
    goneOver_[i] = 1;
  }
  dropMisplaced();
}

/*
A problem queued in a section it doesn't belong to leaves that queue: one from
a file older than the two sections, or queued before the list changed. Left
there it would be out of reach, held by a queue that is blocked. Its own
section picks it up, as a check when one is due and as a new problem otherwise.
*/
void Engine::dropMisplaced() {
  for (Lane lane : {Lane::Code, Lane::Top150}) {
    auto& items = plan_.of(lane).items;
    const auto kept = remove_if(items.begin(), items.end(), [&](const PlanItem& item) {
      const int i = resources_.indexOf(item.id);
      return i >= 0 && laneOf(i) != lane;
    });
    if (kept == items.end()) continue;
    items.erase(kept, items.end());
    dirty_ = true;
  }
}

/*
Your click, except on the check that would retire a problem: there a coach
grade stricter than yours keeps it going (section 3 of config.hpp). The coach
can add a check this way but never remove one.
*/
Click Engine::effectiveClick(const ProblemState& s, const Event& e, int day, const Schedule& schedule) const {
  if (s.track == Track::Retired || applyClick(s, e.click, day, schedule).track != Track::Retired) return e.click;
  const auto found = judged_.find(gradeKey(e.id, formatDate(e.date)));
  if (found == judged_.end() || found->second.dropped || !found->second.hasModelGrade) return e.click;
  return found->second.modelGrade == Click::Blue ? e.click : found->second.modelGrade;
}

Profile Engine::profile(int today) const { return buildProfile(resources_, events_, clock_, today, &judged_); }

// ── The two sections ──────────────────────────────────────────────────────

Lane Engine::section() const { return settings_.section == SECTION_TOP150 ? Lane::Top150 : Lane::Code; }

bool Engine::inLane(const Question& q, Lane lane) const { return (q.top150 > 0) == (lane == Lane::Top150); }

Lane Engine::laneOf(int index) const { return resources_.questions()[index].top150 > 0 ? Lane::Top150 : Lane::Code; }

static const char* laneName(Lane lane) { return lane == Lane::Top150 ? SECTION_TOP150 : SECTION_CODE; }

/*
A problem never graded, or in the Top Interview 150, one not graded yet in this
pass. In the first pass the two are the same thing.
*/
bool Engine::freshIn(Lane lane, int i) const {
  if (!inLane(resources_.questions()[i], lane)) return false;
  return lane == Lane::Top150 ? !goneOver_[i] : states_[i].track == Track::New;
}

// How far this pass over the Top Interview 150 has come. A problem you hid is left out of it.
Json Engine::top150Progress() const {
  int total = 0, done = 0;
  for (int i : resources_.top150()) {
    if (hidden_.count(resources_.questions()[i].id)) continue;
    ++total;
    done += goneOver_[i] != 0;
  }
  return Json::object().set("total", total).set("goneOver", done).set("left", total - done).set("pass", pass_)
      .set("canReset", total > 0 && done == total);
}

// ── Building a day's queue ────────────────────────────────────────────────

vector<char> Engine::takenSet() const {
  vector<char> taken(resources_.questions().size(), 0);
  auto take = [&](const string& id) {
    int i = resources_.indexOf(id);
    if (i >= 0) taken[i] = 1;
  };
  for (const auto& id : hidden_) take(id);
  for (const auto& item : plan_.code.items) take(item.id);
  for (const auto& item : plan_.top150.items) take(item.id);
  return taken;
}

double Engine::exploreToday(int date) const {
  if (settings_.interviewDate.empty()) return -1;
  const int interview = dateFromNow(settings_.interviewDate);
  if (interview < 0) return -1;
  // The curve starts on your first practice day, or today for someone who hasn't practised yet.
  int first = date;
  for (const Event& e : events_) first = min(first, e.date);
  return exploreShare(first, date, interview);
}

RecommendContext Engine::contextFor(Lane lane, int date, const Profile& profile, vector<char>& taken) const {
  const int today = clock_.day(date);
  RecommendContext context;
  context.explore = exploreToday(date);
  // The new problems already in this section's queue and not graded yet: the picker counts them as picked.
  for (const PlanItem& item : plan_.of(lane).items) {
    const int i = resources_.indexOf(item.id);
    if (i >= 0 && item.slot != "review" && freshIn(lane, i)) context.waiting.push_back(i);
  }
  /*
  Every problem you have graded counts once, and so does each new one still
  waiting, so the exploring picks stay evenly spaced from day to day and from
  one pull to the next.
  */
  set<string> graded;
  for (const Event& e : events_) {
    if (resources_.indexOf(e.id) >= 0) graded.insert(e.id);
  }
  context.newSoFar = static_cast<int>(graded.size() + context.waiting.size());
  context.resources = &resources_;
  context.states = &states_;
  context.profile = &profile;
  context.taken = &taken;
  context.fresh.assign(resources_.questions().size(), 0);
  for (size_t i = 0; i < context.fresh.size(); ++i) context.fresh[i] = freshIn(lane, static_cast<int>(i));
  // The list is every problem and no other, so neither your company nor the Premium switch narrows it.
  context.includePremium = lane == Lane::Top150 || settings_.premium;
  context.company = lane == Lane::Top150 || settings_.company.empty() ? -1 : resources_.companyIndex(settings_.company);
  context.slotOffset = today;
  return context;
}

/*
Keeps priority order but avoids two neighbors with the same pattern, because
mixed practice trains telling patterns apart, and that is the skill that
failing to recognize a problem is missing.
*/
static void interleave(vector<PlanItem>& items, const Resources& resources) {
  auto keyOf = [&](const PlanItem& item) -> int {
    int i = resources.indexOf(item.id);
    if (i < 0) return -1;
    const Question& q = resources.questions()[i];
    return q.patterns.empty() ? -2 : q.patterns[0];
  };
  for (size_t i = 1; i < items.size(); ++i) {
    const int previous = keyOf(items[i - 1]);
    if (keyOf(items[i]) != previous) continue;
    for (size_t j = i + 1; j < items.size(); ++j) {
      if (keyOf(items[j]) != previous) {
        rotate(items.begin() + static_cast<long>(i), items.begin() + static_cast<long>(j),
                    items.begin() + static_cast<long>(j) + 1);
        break;
      }
    }
  }
}

/*
The picker's choices for a section. It reaches every problem of the Top
Interview 150 by its main pattern; should it ever leave one out, the list's
own order fills in, so a pass can always be finished.
*/
vector<Pick> Engine::pickNew(Lane lane, int count, RecommendContext& context, Rng& rng) {
  vector<Pick> picks = recommend(count, context, rng);
  if (lane != Lane::Top150) return picks;
  for (int i : resources_.top150()) {
    if (static_cast<int>(picks.size()) >= count) break;
    if (!context.fresh[i] || (*context.taken)[i]) continue;
    (*context.taken)[i] = 1;
    picks.push_back({i, Slot::Practice, "Next on the Top Interview 150 list.", false});
  }
  return picks;
}

// New problems for a section's queue beyond what the day gave: when you ask for more, hide one, or reset.
vector<PlanItem> Engine::drawNew(Lane lane, int date, int count) {
  LanePlan& plan = plan_.of(lane);
  plan.pulls += 1;
  const int today = clock_.day(date);
  const Profile p = profile(today);
  vector<char> taken = takenSet();
  const uint64_t stream = lane == Lane::Top150 ? 300 : 100;
  Rng rng(mixSeed(static_cast<uint64_t>(date), stream + static_cast<uint64_t>(plan.pulls)));
  RecommendContext context = contextFor(lane, date, p, taken);
  context.slotOffset = today + plan.pulls;
  vector<PlanItem> items;
  for (const Pick& pick : pickNew(lane, count, context, rng)) {
    items.push_back({resources_.questions()[pick.question].id, pick.badge(), pick.why});
  }
  return items;
}

void Engine::fillLane(Lane lane, int date, const vector<PlanItem>& before, vector<PlanItem>& out, const Profile& profile,
                      vector<char>& taken, Rng& rng) {
  const auto& questions = resources_.questions();
  const int today = clock_.day(date);
  // Both sections run on the same three numbers.
  const int cap = settings_.codeCap, wantNew = settings_.codeNew, minNew = CODE_NEW_MIN, maxReviews = settings_.codeReviews;

  // A queue rebuilt mid-day keeps what you already finished today.
  int doneReviews = 0;
  for (int i = 0; i < static_cast<int>(questions.size()); ++i) {
    const ProblemState& s = states_[i];
    if (inLane(questions[i], lane) && s.attempts > 0 && s.lastDate == date) {
      out.push_back({questions[i].id, "review", describe(s, PROBLEM_SCHEDULE)});
      taken[i] = 1;
      doneReviews += !gradedAsNew_[i];   // a check, not a new problem
    }
  }

  /*
  A new problem stays until you grade it or hide it, in the order it had. Only
  one your settings now rule out (a Premium problem) drops away, and one the
  picker from before 2026-11-09 chose, which makes way for one the picker in
  section 7 chooses.
  */
  static const char* const oldPicks[] = {"coach", "explore", "sibling", "weak", "wildcard"};
  vector<PlanItem> kept;
  for (const PlanItem& item : before) {
    const int i = resources_.indexOf(item.id);
    if (item.slot == "review" || i < 0 || taken[i] || !inLane(questions[i], lane)) continue;
    if (!freshIn(lane, i)) continue;
    if (find(begin(oldPicks), end(oldPicks), item.slot) != end(oldPicks)) continue;
    if (lane == Lane::Code && questions[i].premium && !settings_.premium) continue;
    kept.push_back(item);
    taken[i] = 1;
  }

  vector<int> due;
  for (int i = 0; i < static_cast<int>(questions.size()); ++i) {
    if (inLane(questions[i], lane) && isDue(states_[i], today) && !taken[i]) due.push_back(i);
  }

  /*
  This sort plus the cut below is the whole bounded queue. Whatever is left
  out stays due, is a day older tomorrow, and so moves up the line.
  */
  sort(due.begin(), due.end(), [&](int a, int b) {
    if (states_[a].due == states_[b].due && states_[a].track == states_[b].track) return a < b;
    return servedBefore(states_[a], states_[b], today);
  });

  /*
  New faces you kept take the day's new slots first, up to the day's
  allowance, so fresh picks only fill what is left and skipped days never pile
  up. Any beyond the allowance are ones you pulled yourself: they stay on top
  of the cap and never push a review out.
  */
  const int keep = static_cast<int>(kept.size());
  const int room = max(0, cap - static_cast<int>(out.size()));
  const int reserve = max(minNew, min(keep, wantNew));
  // At most `maxReviews` checks a day. The rest wait, and keep their place in line.
  const int reviewSlots = min({static_cast<int>(due.size()), max(0, maxReviews - doneReviews),
                                    max(0, room - reserve)});
  const int newSlots = min(wantNew, room - reviewSlots);

  for (int k = 0; k < reviewSlots; ++k) {
    out.push_back({questions[due[k]].id, "review", describe(states_[due[k]], PROBLEM_SCHEDULE)});
    taken[due[k]] = 1;
  }
  out.insert(out.end(), kept.begin(), kept.end());
  if (newSlots - keep > 0) {
    RecommendContext context = contextFor(lane, date, profile, taken);
    for (const Pick& pick : pickNew(lane, newSlots - keep, context, rng)) {
      out.push_back({questions[pick.question].id, pick.badge(), pick.why});
    }
  }
  interleave(out, resources_);
}

/*
Builds today's queue for the section you are working in. The other section is
blocked: its queue is left exactly as it was, for as long as you stay away.
*/
void Engine::ensurePlan(int date) {
  const Lane lane = section();
  LanePlan& plan = plan_.of(lane);
  if (plan.date == date) return;
  // What was queued before, so the new problems you haven't graded can stay.
  const LanePlan before = move(plan);
  plan = LanePlan();
  plan.date = date;
  const Profile p = profile(clock_.day(date));
  vector<char> taken = takenSet();
  Rng rng(mixSeed(static_cast<uint64_t>(date), lane == Lane::Top150 ? 2 : 1));
  fillLane(lane, date, before.items, plan.items, p, taken, rng);
  dirty_ = true;
}

// ── Views ─────────────────────────────────────────────────────────────────

Json Engine::view(int index, int date) const {
  const Question& q = resources_.questions()[index];
  const ProblemState& s = states_[index];
  const Schedule& schedule = PROBLEM_SCHEDULE;
  const int today = clock_.day(date);
  Json v = Json::object();
  v.set("id", q.id).set("title", q.title).set("section", laneName(laneOf(index)));
  v.set("track", trackName(s.track)).set("step", s.step).set("steps", checkCount(schedule, s.track));
  v.set("attempts", s.attempts).set("position", describe(s, schedule)).set("next", nextCheck(s, today));
  if (s.track != Track::New && s.track != Track::Retired) {
    v.set("dueIn", s.due - today);
    // The checks on its way out, each with its gap, and which one is next.
    Json rail = Json::array();
    int at = 0;
    auto add = [&](Track track) {
      for (int k = 0; k < checkCount(schedule, track); ++k) {
        if (track == s.track && k == s.step) at = static_cast<int>(rail.size());
        rail.push(Json::object().set("track", trackName(track)).set("gap", gapText(checkGap(schedule, track, k))));
      }
    };
    add(s.track);
    v.set("rail", rail).set("railAt", at);
  }
  if (s.attempts > 0 && s.lastDate == date) v.set("doneToday", clickName(s.lastClick));
  v.set("number", q.number).set("level", levelName(q.level)).set("rating", q.rating);
  v.set("freq", static_cast<int>(round(q.freq))).set("premium", q.premium);
  v.set("url", "https://leetcode.com/problems/" + q.slug + "/").set("tier", q.tier);
  if (q.top150 > 0) v.set("goneOver", goneOver_[index] != 0);   // in this pass over the list
  return v;
}

Json Engine::detail(int index, int date) const {
  const Question& q = resources_.questions()[index];
  Json v = view(index, date);
  v.set("timebox", timeboxMinutes(q.level));
  v.set("idea", q.idea).set("pitfall", q.pitfall).set("time", q.time).set("space", q.space);

  Json patterns = Json::array();
  for (int p : q.patterns) {
    if (p < static_cast<int>(resources_.patterns().size())) {
      patterns.push(Json::object().set("slug", resources_.patterns()[p].slug).set("name", resources_.patterns()[p].name));
    }
  }
  v.set("patterns", patterns);

  Json companies = Json::array();
  for (const auto& c : q.companies) {
    if (c.first < static_cast<int>(resources_.companies().size())) {
      companies.push(Json::object().set("name", resources_.companies()[c.first].name).set("freq", static_cast<int>(round(c.second))));
    }
  }
  v.set("companies", companies);

  Json history = Json::array();
  for (const Event& e : events_) {
    if (e.id != q.id) continue;
    Json h = Json::object();
    h.set("date", formatDate(e.date)).set("grade", clickName(e.click));
    if (e.secs) h.set("secs", e.secs);
    history.push(move(h));
  }
  v.set("history", history);
  return v;
}

Json Engine::planView(const vector<PlanItem>& items, int date) const {
  Json list = Json::array();
  for (const PlanItem& item : items) {
    int i = resources_.indexOf(item.id);
    if (i < 0) continue;  // a question since removed from the resources
    Json v = view(i, date);
    v.set("slot", item.slot).set("why", item.why);
    list.push(move(v));
  }
  return list;
}

Json Engine::laneCounts(Lane lane, int today) const {
  int counts[5] = {0, 0, 0, 0, 0};
  int due = 0;
  const auto& questions = resources_.questions();
  for (size_t i = 0; i < questions.size(); ++i) {
    if (!inLane(questions[i], lane)) continue;
    ++counts[static_cast<int>(states_[i].track)];
    due += isDue(states_[i], today);
  }
  return Json::object().set("new", counts[0]).set("red", counts[1]).set("yellow", counts[2])
      .set("blue", counts[3]).set("retired", counts[4]).set("due", due);
}

// ── Commands ──────────────────────────────────────────────────────────────

Json Engine::cmdToday(int date) {
  ensurePlan(date);
  const int today = clock_.day(date);
  const Lane chosen = section();

  // The section you are working in shows its queue. The other is blocked and shows only what is waiting in it.
  auto lane = [&](Lane which) {
    const vector<PlanItem>& items = plan_.of(which).items;
    const bool blocked = which != chosen;
    int done = 0, waiting = 0;
    vector<char> listed(resources_.questions().size(), 0);
    for (const PlanItem& item : items) {
      int i = resources_.indexOf(item.id);
      if (i < 0) continue;
      if (blocked) {
        waiting += item.slot != "review" && freshIn(which, i);
        continue;
      }
      listed[i] = 1;
      done += states_[i].attempts > 0 && states_[i].lastDate == date;
    }
    int overflow = 0;
    for (size_t i = 0; i < resources_.questions().size(); ++i) {
      if (!listed[i] && inLane(resources_.questions()[i], which) && isDue(states_[i], today)) ++overflow;
    }
    Json view = Json::object().set("items", blocked ? Json::array() : planView(items, date)).set("done", done)
                    .set("total", blocked ? 0 : static_cast<int>(items.size())).set("overflow", overflow)
                    .set("counts", laneCounts(which, today)).set("blocked", blocked).set("waiting", waiting);
    if (which == Lane::Top150) view.set("list", top150Progress());
    return view;
  };

  return Json::object().set("ok", true).set("date", formatDate(date)).set("day", today)
      .set("studyDays", clock_.activeDays()).set("section", laneName(chosen))
      .set("code", lane(Lane::Code)).set("top150", lane(Lane::Top150));
}

Json Engine::cmdMore(const Json& r, int date) {
  ensurePlan(date);
  const Lane lane = !r.has("lane") ? section() : r["lane"].asStr() == SECTION_TOP150 ? Lane::Top150 : Lane::Code;
  if (lane != section()) return failure("That section is blocked while you work in the other one. Switch to it first.");
  auto& items = plan_.of(lane).items;
  int want = max(1, r["n"].asInt(1));
  const int today = clock_.day(date);
  const auto& questions = resources_.questions();
  vector<char> taken = takenSet();

  // Anything that rolled over goes first.
  vector<int> due;
  for (int i = 0; i < static_cast<int>(questions.size()); ++i) {
    if (inLane(questions[i], lane) && isDue(states_[i], today) && !taken[i]) due.push_back(i);
  }
  sort(due.begin(), due.end(), [&](int a, int b) {
    if (states_[a].due == states_[b].due && states_[a].track == states_[b].track) return a < b;
    return servedBefore(states_[a], states_[b], today);
  });
  for (int i : due) {
    if (want == 0) break;
    items.push_back({questions[i].id, "review", describe(states_[i], PROBLEM_SCHEDULE)});
    --want;
  }
  if (want > 0) {
    const vector<PlanItem> fresh = drawNew(lane, date, want);
    items.insert(items.end(), fresh.begin(), fresh.end());
  }
  dirty_ = true;
  return cmdToday(date);
}

/*
Starts the next pass over the Top Interview 150, once every problem of it has
been gone over (section 5 of config.hpp). One line in the log, so undo takes
it back.
*/
Json Engine::cmdTop150Reset(int date) {
  const Json progress = top150Progress();
  if (!progress["canReset"].asBool()) {
    const int left = progress["left"].asInt();
    return failure(to_string(left) + (left == 1 ? " problem" : " problems") +
                   " of the Top Interview 150 still to go over in this pass. Reset comes after the last one.");
  }
  Event e;
  e.id = TOP150_RESET_ID;
  e.click = Click::Blue;   // a click is stored with every line; this one grades nothing
  e.date = date;
  events_.push_back(move(e));
  rebuild();
  plan_.top150.date = -1;  // rebuilt on the next "today"
  dirty_ = true;
  /*
  What you finished today already fills the day, so the rebuilt queue may have
  no room for a new problem. A reset should show the new pass starting, so the
  day's new problems come anyway.
  */
  if (section() == Lane::Top150) {
    ensurePlan(date);
    const auto& items = plan_.top150.items;
    const bool anyNew = any_of(items.begin(), items.end(), [&](const PlanItem& item) {
      const int i = resources_.indexOf(item.id);
      return i >= 0 && item.slot != "review" && freshIn(Lane::Top150, i);
    });
    if (!anyNew && settings_.codeNew > 0) {
      const vector<PlanItem> fresh = drawNew(Lane::Top150, date, settings_.codeNew);
      plan_.top150.items.insert(plan_.top150.items.end(), fresh.begin(), fresh.end());
    }
  }
  return cmdToday(date);
}

Json Engine::cmdGrade(const Json& r, int date) {
  const string& id = r["id"].asStr();
  const int index = resources_.indexOf(id);
  if (index < 0) return failure("unknown question: " + id);
  Click click;
  if (!parseClick(r["grade"].asStr(), &click)) return failure("grade must be b, y or r");

  // Grading again on the same day corrects the earlier click. One from before a reset belongs to the pass before.
  for (size_t i = events_.size(); i-- > 0;) {
    if (events_[i].date != date || events_[i].id == TOP150_RESET_ID) break;
    if (events_[i].id == id) {
      events_.erase(events_.begin() + static_cast<long>(i));
      rebuild();
      break;
    }
  }

  const ProblemState before = states_[index];

  Event e;
  e.id = id;
  e.click = click;
  e.date = date;
  e.secs = r["secs"].asInt();
  e.hinted = r["hinted"].asBool(false);
  e.mock = r["mock"].asBool(false);
  events_.push_back(move(e));
  rebuild();
  dirty_ = true;

  // A problem graded outside the plan still belongs to today's work.
  const ProblemState& after = states_[index];
  return Json::object().set("ok", true).set("problem", view(index, date))
      .set("before", describe(before, PROBLEM_SCHEDULE)).set("after", describe(after, PROBLEM_SCHEDULE))
      .set("next", nextCheck(after, clock_.day(date)));
}

Json Engine::cmdUndo(const Json& r) {
  if (events_.empty()) return failure("nothing to undo");
  string id = r["id"].asStr();
  size_t at = events_.size() - 1;
  if (!id.empty()) {
    bool found = false;
    for (size_t i = events_.size(); i-- > 0;) {
      if (events_[i].id == id) { at = i; found = true; break; }
    }
    if (!found) return failure("no grades recorded for " + id);
  }
  id = events_[at].id;
  events_.erase(events_.begin() + static_cast<long>(at));
  rebuild();
  dirty_ = true;
  // The last line was a reset of the Top Interview 150: the pass before it is back.
  const bool reset = id == TOP150_RESET_ID;
  if (reset) plan_.top150.date = -1;
  return Json::object().set("ok", true).set("id", id).set("reset", reset);
}

Json Engine::cmdProblem(const Json& r, int date) {
  const int index = resources_.indexOf(r["id"].asStr());
  if (index < 0) return failure("unknown question: " + r["id"].asStr());
  return Json::object().set("ok", true).set("problem", detail(index, date));
}

Json Engine::cmdLibrary(const Json& r, int date) {
  const string section = r["section"].asStr();   // "code", "top150", or empty for both
  const string status = r["status"].asStr();  // a track name or "due"
  const int pattern = r.has("pattern") ? resources_.patternIndex(r["pattern"].asStr()) : -1;
  const bool curatedOnly = r["curated"].asBool(false);
  string search = r["q"].asStr();
  transform(search.begin(), search.end(), search.begin(), [](unsigned char c) { return tolower(c); });
  if (!search.empty() && search[0] == '#') search.erase(0, 1);

  const int today = clock_.day(date);
  const int company = settings_.company.empty() ? -1 : resources_.companyIndex(settings_.company);
  const auto& questions = resources_.questions();
  vector<int> rows;
  for (int i = 0; i < static_cast<int>(questions.size()); ++i) {
    const Question& q = questions[i];
    const ProblemState& s = states_[i];
    if (!section.empty() && section != laneName(laneOf(i))) continue;
    if (curatedOnly && q.tier == 0) continue;
    if (r.has("pattern") && find(q.patterns.begin(), q.patterns.end(), pattern) == q.patterns.end()) continue;
    if (status == "due") { if (!isDue(s, today)) continue; }
    else if (!status.empty() && status != trackName(s.track)) continue;
    if (!search.empty()) {
      string title = q.title;
      transform(title.begin(), title.end(), title.begin(), [](unsigned char c) { return tolower(c); });
      if (title.find(search) == string::npos && to_string(q.number) != search) continue;
    }
    rows.push_back(i);
  }

  // Your list first, then what gets asked most.
  stable_sort(rows.begin(), rows.end(), [&](int a, int b) {
    const Question& x = questions[a];
    const Question& y = questions[b];
    const int tx = x.tier ? x.tier : 9, ty = y.tier ? y.tier : 9;
    if (tx != ty) return tx < ty;
    return resources_.frequency(a, company) > resources_.frequency(b, company);
  });

  const int offset = max(0, r["offset"].asInt(0));
  const int limit = min(500, max(1, r["limit"].asInt(100)));
  Json list = Json::array();
  for (int k = offset; k < static_cast<int>(rows.size()) && k < offset + limit; ++k) list.push(view(rows[k], date));
  return Json::object().set("ok", true).set("total", static_cast<int>(rows.size())).set("rows", list);
}

Json Engine::cmdFacets(int) {
  Json patterns = Json::array();
  for (const Pattern& p : resources_.patterns()) {
    patterns.push(Json::object().set("slug", p.slug).set("name", p.name).set("algo", p.algorithm));
  }
  Json companies = Json::array();
  for (const Company& c : resources_.companies()) companies.push(Json::object().set("slug", c.slug).set("name", c.name));
  return Json::object().set("ok", true).set("patterns", patterns)
      .set("companies", companies).set("questions", static_cast<int>(resources_.questions().size()));
}

Json Engine::cmdMock(const Json& r, int date) {
  // New problems only, from the section you are working in, no labels shown, one clock. The UI runs the timer.
  const int today = clock_.day(date);
  const Profile p = profile(today);
  vector<char> taken = takenSet();
  // The queue's picks stay out of the mock, but your reviews are irrelevant here.
  Rng rng(mixSeed(static_cast<uint64_t>(date), 500 + static_cast<uint64_t>(r["roll"].asInt())));
  RecommendContext context = contextFor(section(), date, p, taken);
  context.waiting.clear();        // what is waiting in your queue doesn't steer a mock
  context.slotOffset = 0;         // Weak first, then Wildcard
  context.mock = true;            // a real interview doesn't follow your coach
  Json items = Json::array();
  for (const Pick& pick : recommend(MOCK_PROBLEMS, context, rng)) {
    Json v = view(pick.question, date);
    v.set("slot", pick.badge()).set("why", pick.why);
    items.push(move(v));
  }
  return Json::object().set("ok", true).set("minutes", MOCK_MINUTES).set("items", items);
}

// Your two ratings on the problems' contest scale, as "insights" and "standing" send them.
static Json ratingView(const Profile& p) {
  return Json::object().set("you", static_cast<int>(lround(p.rating))).set("spread", static_cast<int>(lround(p.ratingSpread)))
      .set("code", static_cast<int>(lround(p.codeRating)))
      .set("tries", p.ratedTries).set("aimAbove", static_cast<int>(lround(STRETCH)));
}

Json Engine::cmdInsights(int date) {
  const int today = clock_.day(date);
  const Profile p = profile(today);
  const auto& patterns = resources_.patterns();

  vector<int> seen(patterns.size(), 0), total(patterns.size(), 0);
  for (size_t i = 0; i < resources_.questions().size(); ++i) {
    const Question& q = resources_.questions()[i];
    for (int p : q.patterns) {
      if (p >= static_cast<int>(patterns.size())) continue;
      ++total[p];
      seen[p] += states_[i].attempts > 0;
    }
  }

  auto evidence = [](const Evidence& e) {
    Json j = Json::object().set("n", round(e.total * 10) / 10);
    if (e.total > 0) j.set("rate", round(e.rate() * 100) / 100);
    return j;
  };

  vector<int> order;
  for (int i = 0; i < static_cast<int>(patterns.size()); ++i) {
    if (p.patterns[i].attempts > 0) order.push_back(i);
  }
  sort(order.begin(), order.end(), [&](int a, int b) {
    if (p.patterns[a].attempts != p.patterns[b].attempts) return p.patterns[a].attempts > p.patterns[b].attempts;
    return a < b;
  });

  Json rows = Json::array();
  for (int i : order) {
    const PatternStats& s = p.patterns[i];
    rows.push(Json::object().set("slug", patterns[i].slug).set("name", patterns[i].name)
                  .set("attempts", s.attempts).set("mastery", round(s.mastery() * 100) / 100)
                  .set("cold", evidence(s.cold)).set("review", evidence(s.review))
                  .set("memorizing", s.hasMemorizeSignal()).set("rating", static_cast<int>(lround(s.rating)))
                  .set("codeRating", static_cast<int>(lround(s.codeRating)))
                  .set("startOverStep", s.startOverStep).set("seen", seen[i]).set("total", total[i]));
  }

  /*
  What your judged code shows most: each flaw, and the thinking side. Empty
  until the coach has judged code or you have gone over a time box.
  */
  const auto share = p.needShare();
  vector<int> needed;
  for (int n = 0; n < NEED_COUNT; ++n) {
    if (p.needs[n] > 0) needed.push_back(n);
  }
  stable_sort(needed.begin(), needed.end(), [&](int a, int b) { return share[a] > share[b]; });
  Json needs = Json::array();
  for (int n : needed) {
    Json row = Json::object().set("slug", needSlug(n)).set("label", needLabel(n))
                   .set("share", round(share[n] * 100) / 100);
    if (n < FLAW_COUNT) row.set("count", p.flawCounts[n]);
    needs.push(move(row));
  }

  /*
  Plain sentences for the top of the page. Each one needs enough evidence
  to be worth saying, so a new user sees none of them. The clock's flaw isn't
  something the coach saw, so it never leads this one.
  */
  Json notes = Json::array();
  for (int n : needed) {
    if (n >= FLAW_COUNT || FLAWS[n].byClock || p.flawCounts[n] == 0) continue;
    notes.push(Json::object().set("kind", "flaw").set("text",
        string("The slip your coach sees most: ") + needLabel(n) + ", in " + to_string(p.flawCounts[n]) +
        " of " + to_string(p.judgedWithCode) + " judged attempts with code."));
    break;
  }
  // Where new problems aim: DIFFICULTY in config.hpp.
  if (p.ratedTries > 0) {
    notes.push(Json::object().set("kind", "rating").set("text",
        "Your rating for the idea: " + to_string(lround(p.rating)) + ", give or take " + to_string(lround(p.ratingSpread)) +
        ", from " + to_string(p.ratedTries) + " first tries. New problems aim " + to_string(lround(STRETCH)) +
        " above it on their pattern, where you would find the approach yourself about 3 times in 10. "
        "Your rating for working code: " + to_string(lround(p.codeRating)) +
        ". A pattern where that is lower comes up more often."));
  }
  for (size_t i = 0; i < patterns.size(); ++i) {
    const int step = p.patterns[i].startOverStep;
    if (step == 0) continue;
    notes.push(Json::object().set("kind", "start-over").set("text", patterns[i].name + (step == 1
        ? " is starting over: you showed zero clue, so its new problems are Easy until you find a key step yourself."
        : " is climbing back: one Medium, and after the next key step you find yourself, back to your aim.")));
  }
  for (int i : order) {
    const PatternStats& s = p.patterns[i];
    const int review = static_cast<int>(round(s.review.rate() * 100));
    const int cold = static_cast<int>(round(s.cold.rate() * 100));
    if (s.hasMemorizeSignal()) {
      notes.push(Json::object().set("kind", "memorize").set("text",
          patterns[i].name + ": " + to_string(review) + "% on reviews, " + to_string(cold) +
          "% on new faces. You may be memorizing answers."));
    }
  }
  const auto graded = count_if(events_.begin(), events_.end(), [](const Event& e) { return e.id != TOP150_RESET_ID; });
  return Json::object().set("ok", true).set("patterns", rows).set("needs", needs).set("notes", notes)
      .set("graded", static_cast<int>(graded)).set("rating", ratingView(p));
}

/*
Where you stand, for the top of Today: your two ratings, and how the next new
problems of the section you are working in are shared among the patterns. Like "recommend" it is a dry run and
changes nothing. The shares come from the picker itself (patternOdds), so
what is shown can't drift from what is picked.
*/
Json Engine::cmdStanding(int date) {
  const Profile p = profile(clock_.day(date));
  vector<char> taken = takenSet();
  const RecommendContext context = contextFor(section(), date, p, taken);
  const auto& patterns = resources_.patterns();

  vector<PatternOdds> odds = patternOdds(context);
  stable_sort(odds.begin(), odds.end(), [](const PatternOdds& a, const PatternOdds& b) { return a.share > b.share; });

  // Tried patterns by their share of the pull, and the ones still new by how much each gets asked.
  Json pull = Json::array(), untried = Json::array();
  int left = 0;
  for (const PatternOdds& o : odds) {
    const PatternStats& s = p.patterns[o.pattern];
    Json row = Json::object().set("slug", patterns[o.pattern].slug).set("name", patterns[o.pattern].name)
                   .set("share", round(o.share * 1000) / 1000);
    if (o.isNew) {
      untried.push(move(row));
      ++left;
      continue;
    }
    row.set("idea", static_cast<int>(lround(s.rating))).set("code", static_cast<int>(lround(s.codeRating)))
        .set("weak", round(o.weak * 10) / 10).set("recent", round(o.recent * 100) / 100).set("why", o.why);
    pull.push(move(row));
  }

  // The share of new problems that leave the pull for new ground, as section 7 of config.hpp splits them.
  auto percent = [](double share) { return to_string(lround(share * 100)) + "%"; };
  double share = 0;
  string goesTo, rule;
  const string newPattern = "a new pattern, one that has never been the main pattern of a problem you tried";
  if (context.explore >= 0) {
    share = context.explore;
    goesTo = "new ground today";
    rule = percent(share) + " of today's new problems go to new ground: " + newPattern +
           ", then a finer topic you haven't done. That share falls to " + percent(EXPLORE_END) + " by your interview.";
  } else if (left > 0) {
    share = NEW_PATTERN_SHARE;
    goesTo = "a new pattern";
    rule = percent(share) + " of new problems go to " + newPattern + ", until none is left.";
  } else {
    share = 1.0 / NEW_GROUND_EVERY;
    goesTo = "a finer topic you haven't done";
    rule = "One new problem in " + to_string(NEW_GROUND_EVERY) + " goes to a finer topic you haven't done.";
  }

  // The pull in words, with the numbers it runs on, so no front end repeats a rule.
  auto plain = [](double value) {
    const long tenths = lround(value * 10);
    return to_string(tenths / 10) + (tenths % 10 ? "." + to_string(tenths % 10) : "");
  };
  const string pullRule =
      "Pull is how much a pattern gets asked × weak × recent. Weak doubles for every " + plain(WEAK_DOUBLES_EVERY) +
      " points its working-code rating sits below your overall one and halves for every " + plain(WEAK_DOUBLES_EVERY) +
      " above, between " + plain(WEAK_PULL_LEAST) + "× and " + plain(WEAK_PULL_MOST) + "×. Recent is " +
      plain(PULL_KEPT_PER_RECENT_PROBLEM) + "× for each new problem of it you solved in the last " +
      to_string(RECENT_DAYS) + " study days. These shares are the standing ones: a pattern with a new problem "
      "waiting in your queue sits out until you grade or hide that one.";

  /*
  New problems you haven't graded take the day's new slots first (fillLane),
  so while as many wait as you get in a day, nothing fresh is picked.
  */
  return Json::object().set("ok", true).set("rating", ratingView(p))
      .set("newGround", Json::object().set("share", round(share * 100) / 100).set("goesTo", goesTo).set("left", left)
                            .set("rule", rule).set("patterns", untried))
      .set("pull", pull).set("pullRule", pullRule)
      .set("waiting", static_cast<int>(context.waiting.size())).set("newADay", settings_.codeNew);
}

Json Engine::cmdSimilar(const Json& r, int date) {
  const int index = resources_.indexOf(r["id"].asStr());
  if (index < 0) return failure("unknown question: " + r["id"].asStr());
  const int count = min(50, max(1, r["n"].asInt(8)));
  const bool unseenOnly = r["unseen"].asBool(false);
  const auto& questions = resources_.questions();

  vector<pair<double, int>> scored;
  for (int i = 0; i < static_cast<int>(questions.size()); ++i) {
    if (i == index) continue;
    if (unseenOnly && states_[i].attempts > 0) continue;
    if (!settings_.premium && questions[i].premium) continue;
    double s = resources_.similarity(index, i);
    if (s > 0) scored.emplace_back(-s, i);
  }
  const size_t top = min(scored.size(), static_cast<size_t>(count));
  partial_sort(scored.begin(), scored.begin() + static_cast<long>(top), scored.end());
  Json rows = Json::array();
  for (size_t k = 0; k < top; ++k) {
    Json v = view(scored[k].second, date);
    v.set("similarity", round(-scored[k].first * 100) / 100);
    rows.push(move(v));
  }
  return Json::object().set("ok", true).set("rows", rows);
}

Json Engine::cmdExplain(const Json& r) {
  const string& id = r["id"].asStr();
  const int index = resources_.indexOf(id);
  if (index < 0) return failure("unknown question: " + id);
  const Schedule& schedule = PROBLEM_SCHEDULE;
  ProblemState s;
  Json steps = Json::array();
  for (const Event& e : events_) {
    if (e.id != id) continue;
    const int day = clock_.day(e.date);
    const Click click = effectiveClick(s, e, day, schedule);
    const Move moveForClick = schedule.rules[static_cast<int>(s.track)][static_cast<int>(click)];
    const string from = describe(s, schedule);
    s = applyClick(s, click, day, schedule, seedOf(id));
    Json step = Json::object().set("date", formatDate(e.date)).set("day", day).set("click", clickName(e.click))
                    .set("from", from).set("move", moveName(moveForClick)).set("to", describe(s, schedule))
                    .set("due", s.track == Track::Retired ? Json() : Json(s.due));
    if (click != e.click) step.set("coach", clickName(click));   // the coach's stricter grade kept it going
    steps.push(move(step));
  }
  return Json::object().set("ok", true).set("id", id).set("steps", steps);
}

Json Engine::cmdSimulate(const Json& r) {
  // Walks a problem through a list of clicks, each done the day it falls due. "id" picks whose extra days to draw.
  const Schedule& schedule = PROBLEM_SCHEDULE;
  const uint64_t seed = seedOf(r["id"].asStr());
  ProblemState s;
  int day = 1;
  Json steps = Json::array();
  for (const Json& c : r["clicks"].items()) {
    Click click;
    if (!parseClick(c.asStr(), &click)) return failure("clicks must be b, y or r");
    const Move moveForClick = schedule.rules[static_cast<int>(s.track)][static_cast<int>(click)];
    const string from = describe(s, schedule);
    s = applyClick(s, click, day, schedule, seed);
    Json step = Json::object().set("day", day).set("click", clickName(click)).set("from", from)
                    .set("move", moveName(moveForClick)).set("to", describe(s, schedule));
    if (s.track != Track::Retired) {
      step.set("gap", s.due - day);
      day = s.due;
    }
    steps.push(move(step));
  }
  return Json::object().set("ok", true).set("steps", steps);
}

Json Engine::cmdRules() {
  // Each track's checks as {base, spread}, and the click table, for one schedule.
  auto described = [](const Schedule& schedule) {
    Json checks = Json::object();
    for (Track track : {Track::Red, Track::Yellow, Track::Blue}) {
      Json list = Json::array();
      for (int k = 0; k < checkCount(schedule, track); ++k) {
        const Gap gap = checkGap(schedule, track, k);
        list.push(Json::object().set("base", gap.base).set("spread", gap.spread));
      }
      checks.set(trackName(track), list);
    }
    Json table = Json::object();
    const char* tracks[] = {"new", "red", "yellow", "blue", "retired"};
    for (int t = 0; t < 5; ++t) {
      table.set(tracks[t], Json::object().set("b", moveName(schedule.rules[t][0])).set("y", moveName(schedule.rules[t][1]))
                               .set("r", moveName(schedule.rules[t][2])));
    }
    return Json::object().set("checks", checks).set("rules", table);
  };
  return Json::object().set("ok", true)
      .set("problems", described(PROBLEM_SCHEDULE))
      .set("clock", settings_.clock == ClockMode::CalendarDays ? "calendar" : "study")
      .set("rollover", DAY_ROLLOVER_HOUR)
      .set("codeCap", settings_.codeCap).set("codeNew", settings_.codeNew).set("codeReviews", settings_.codeReviews)
      .set("section", settings_.section)
      .set("judgementsFile", JUDGEMENTS_FILE).set("oldJudgementsFile", OLD_JUDGEMENTS_FILE)
      .set("lastReviewFile", LAST_REVIEW_FILE);
}

Json Engine::cmdSettings(const Json& r, int date) {
  const Json& s = r["set"];
  if (s.isObject()) {
    // Checked before anything changes, so a bad date leaves every setting as it was.
    const string& interview = s["interviewDate"].asStr();
    if (s.has("interviewDate") && !interview.empty() && (interview.size() != 10 || dateFromNow(interview) < 0)) {
      return failure("interviewDate must look like 2026-12-15, or be empty for none.");
    }
    const string& chosen = s["section"].asStr();
    if (s.has("section") && chosen != SECTION_CODE && chosen != SECTION_TOP150) {
      return failure(string("section must be ") + SECTION_CODE + " or " + SECTION_TOP150 + ".");
    }
    bool changed = false;
    auto setInt = [&](const char* key, int low, int high, int& field) {
      if (!s.has(key)) return;
      const int value = min(high, max(low, s[key].asInt(field)));
      changed = changed || value != field;
      field = value;
    };
    setInt("codeCap", 1, 50, settings_.codeCap);
    setInt("codeNew", 0, 20, settings_.codeNew);
    setInt("codeReviews", 0, 50, settings_.codeReviews);
    if (s.has("company")) { settings_.company = s["company"].asStr(); changed = true; }
    if (s.has("premium")) { settings_.premium = s["premium"].asBool(false); changed = true; }
    if (s.has("clock")) {
      settings_.clock = s["clock"].asStr() == "calendar" ? ClockMode::CalendarDays : ClockMode::StudyDays;
      changed = true;
    }
    if (s.has("interviewDate") && interview != settings_.interviewDate) {
      settings_.interviewDate = interview;
      changed = true;
    }
    if (changed) {
      rebuild();
      // Both rebuilt on their next "today", keeping what is done and the new problems still waiting.
      plan_.code.date = plan_.top150.date = -1;
      dirty_ = true;
    }
    // Changing section rebuilds nothing: each queue is as you left it, and the one you turn to catches up to today.
    if (s.has("section") && chosen != settings_.section) {
      settings_.section = chosen;
      dirty_ = true;
    }
  }
  Json settings = Json::object()
      .set("codeCap", settings_.codeCap).set("codeNew", settings_.codeNew).set("codeReviews", settings_.codeReviews)
      .set("section", settings_.section)
      .set("clock", settings_.clock == ClockMode::CalendarDays ? "calendar" : "study")
      .set("company", settings_.company).set("premium", settings_.premium)
      .set("interviewDate", settings_.interviewDate);
  // Today's point on the curve, so a front end can show what the date does.
  const double share = date >= 0 ? exploreToday(date) : -1;
  if (share >= 0) settings.set("exploreToday", round(share * 100) / 100).set("exploreEnd", EXPLORE_END);
  return Json::object().set("ok", true).set("settings", settings);
}

Json Engine::cmdHide(const Json& r, int date) {
  const string& id = r["id"].asStr();
  const int index = resources_.indexOf(id);
  if (index < 0) return failure("unknown question: " + id);
  hidden_.insert(id);
  ensurePlan(date);
  const Lane lane = laneOf(index);
  auto& items = plan_.of(lane).items;
  auto it = find_if(items.begin(), items.end(), [&](const PlanItem& item) { return item.id == id; });
  if (it != items.end()) {
    const size_t position = static_cast<size_t>(it - items.begin());
    items.erase(it);
    // Fill the hole with another new problem in the same place.
    const vector<PlanItem> fresh = drawNew(lane, date, 1);
    if (!fresh.empty()) items.insert(items.begin() + static_cast<long>(position), fresh[0]);
  }
  dirty_ = true;
  return cmdToday(date);
}

Json Engine::cmdImport(const Json& r) {
  // Reads the older tracker's export: [{"id":128,"log":[{"d":"...","g":"r"}]}]
  int added = 0, skipped = 0;
  for (const Json& entry : r["problems"].items()) {
    const string id = "lc" + to_string(entry["id"].asInt());
    for (const Json& log : entry["log"].items()) {
      Event e;
      e.id = id;
      e.date = parseDate(log["d"].asStr());
      if (e.date < 0 || !parseClick(log["g"].asStr(), &e.click)) { ++skipped; continue; }
      const bool exists = any_of(events_.begin(), events_.end(), [&](const Event& x) {
        return x.id == e.id && x.date == e.date;
      });
      if (exists) { ++skipped; continue; }
      events_.push_back(move(e));
      ++added;
    }
  }
  if (added) {
    rebuild();
    plan_.code.date = plan_.top150.date = -1;  // rebuilt on their next "today", keeping the new problems still waiting
    dirty_ = true;
  }
  return Json::object().set("ok", true).set("added", added).set("skipped", skipped);
}

Json Engine::cmdRecommend(const Json& r, int date) {
  // A dry run: shows what would be picked and changes nothing.
  const Lane lane = !r.has("lane") ? section() : r["lane"].asStr() == SECTION_TOP150 ? Lane::Top150 : Lane::Code;
  const int today = clock_.day(date);
  const Profile p = profile(today);
  vector<char> taken = takenSet();
  Rng rng(mixSeed(static_cast<uint64_t>(date), 900 + static_cast<uint64_t>(r["roll"].asInt())));
  RecommendContext context = contextFor(lane, date, p, taken);
  Json rows = Json::array();
  for (const Pick& pick : pickNew(lane, min(50, max(1, r["n"].asInt(5))), context, rng)) {
    Json v = view(pick.question, date);
    v.set("slot", pick.badge()).set("why", pick.why);
    rows.push(move(v));
  }
  return Json::object().set("ok", true).set("rows", rows);
}

/*
── Attempts ──────────────────────────────────────────────────────────────
The core decides whether an attempt counts and what it is called. The front
end writes the file, because the core has no file system in a browser.
*/

/*
"2026-11-06T21:30" as a file name. Only the date in `now` has been checked,
so anything but digits and the T becomes a dash, which keeps the rest of the
string out of the path.
*/
Json Engine::cmdAttempt(const Json& r, int date) {
  const string& id = r["id"].asStr();
  const int index = resources_.indexOf(id);
  if (index < 0) return failure("unknown question: " + id);
  const Question& q = resources_.questions()[index];

  const string& code = r["code"].asStr();
  if (code.find_first_not_of(" \t\r\n") == string::npos) return failure("Nothing to save, the code is empty.");
  if (code.find('\0') != string::npos) return failure("That isn't text, so it can't be saved as code.");
  if (static_cast<int>(code.size()) > ATTEMPT_MAX_BYTES) {
    return failure("That's " + to_string(code.size() / 1024) + " KB, too long to be a solution. The limit is " +
                   to_string(ATTEMPT_MAX_BYTES / 1024) + " KB.");
  }

  /*
  One file per problem per study day, with every paste in order. The front end
  sends the day's file as it stands and appends `block` to it, so a failed
  read can never cost an earlier paste.
  */
  const string& existing = r["existing"].asStr();
  int pastes = 0;
  size_t lastStart = string::npos;   // where the last paste's code begins
  for (size_t at = 0; at < existing.size();) {
    size_t end = existing.find('\n', at);
    if (end == string::npos) end = existing.size();
    if (existing.compare(at, strlen(PASTE_HEADER), PASTE_HEADER) == 0) {
      ++pastes;
      lastStart = min(end + 1, existing.size());
    }
    at = end + 1;
  }
  const string stem = string(ATTEMPT_FOLDER) + "/" + id + "/" + formatDate(date);
  auto trimmed = [](string text) {
    while (!text.empty() && isspace(static_cast<unsigned char>(text.back()))) text.pop_back();
    return text;
  };

  // A second press of the same paste adds nothing.
  if (lastStart != string::npos && trimmed(existing.substr(lastStart)) == trimmed(code)) {
    return Json::object().set("ok", true).set("id", id).set("stem", stem).set("ext", ATTEMPT_EXTENSION)
        .set("paste", pastes).set("block", "").set("note", "Same as your last paste, so nothing was added.");
  }

  // Only a clock time from "now" goes in the file, and only the date in the path.
  const string& now = r["now"].asStr();
  string clock = now.size() >= 16 ? now.substr(11, 5) : "";
  const auto digit = [&](size_t k) { return isdigit(static_cast<unsigned char>(clock[k])) != 0; };
  if (clock.size() != 5 || !digit(0) || !digit(1) || clock[2] != ':' || !digit(3) || !digit(4)) clock = "--:--";

  string block;
  if (!existing.empty()) block += existing.back() == '\n' ? "\n" : "\n\n";
  block += string(PASTE_HEADER) + to_string(pastes + 1) + " at " + clock + " ──\n";
  block += code;
  if (code.back() != '\n') block += '\n';

  const int lines = static_cast<int>(count(code.begin(), code.end(), '\n')) + (code.back() == '\n' ? 0 : 1);
  return Json::object().set("ok", true).set("id", id).set("stem", stem).set("ext", ATTEMPT_EXTENSION)
      .set("paste", pastes + 1).set("block", block)
      .set("note", "Saved paste " + to_string(pastes + 1) + " of the day, " + to_string(lines) +
                       (lines == 1 ? " line, on " : " lines, on ") + q.title + ".");
}

// ── The one door ──────────────────────────────────────────────────────────

string Engine::call(string_view request) {
  string error;
  Json r = Json::parse(request, &error);
  if (!r.isObject()) return failure("request is not valid JSON: " + error).dump();
  if (!resourcesLoaded_) return failure("the resources are not loaded").dump();

  const string& cmd = r["cmd"].asStr();
  int date = -1;
  if (r.has("now")) {
    date = dateFromNow(r["now"].asStr());
    if (date < 0) return failure("now must look like 2026-11-06T21:30").dump();
  }

  auto needsDate = [&](Json (Engine::*handler)(int)) {
    return date < 0 ? failure("this command needs \"now\"") : (this->*handler)(date);
  };
  auto needsDateAnd = [&](Json (Engine::*handler)(const Json&, int)) {
    return date < 0 ? failure("this command needs \"now\"") : (this->*handler)(r, date);
  };

  Json response;
  if (cmd == "today") response = needsDate(&Engine::cmdToday);
  else if (cmd == "more") response = needsDateAnd(&Engine::cmdMore);
  else if (cmd == "grade") response = needsDateAnd(&Engine::cmdGrade);
  else if (cmd == "undo") response = cmdUndo(r);
  else if (cmd == "top150-reset") response = needsDate(&Engine::cmdTop150Reset);
  else if (cmd == "problem") response = needsDateAnd(&Engine::cmdProblem);
  else if (cmd == "library") response = needsDateAnd(&Engine::cmdLibrary);
  else if (cmd == "facets") response = needsDate(&Engine::cmdFacets);
  else if (cmd == "mock") response = needsDateAnd(&Engine::cmdMock);
  else if (cmd == "insights") response = needsDate(&Engine::cmdInsights);
  else if (cmd == "standing") response = needsDate(&Engine::cmdStanding);
  else if (cmd == "similar") response = needsDateAnd(&Engine::cmdSimilar);
  else if (cmd == "explain") response = cmdExplain(r);
  else if (cmd == "simulate") response = cmdSimulate(r);
  else if (cmd == "rules") response = cmdRules();
  else if (cmd == "settings") response = cmdSettings(r, date);
  else if (cmd == "hide") response = needsDateAnd(&Engine::cmdHide);
  else if (cmd == "import") response = cmdImport(r);
  else if (cmd == "recommend") response = needsDateAnd(&Engine::cmdRecommend);
  else if (cmd == "attempt") response = needsDateAnd(&Engine::cmdAttempt);
  else if (cmd == "overview") response = needsDateAnd(&Engine::cmdOverview);
  else if (cmd == "pending") response = needsDateAnd(&Engine::cmdPending);
  else if (cmd == "judgement") response = needsDateAnd(&Engine::cmdJudgement);
  else if (cmd == "drop") response = needsDateAnd(&Engine::cmdDrop);
  else if (cmd == "commit") response = needsDateAnd(&Engine::cmdCommit);
  else if (cmd == "judgements") response = cmdJudgements(r);
  else if (cmd == "search") response = cmdSearch(r);
  else if (cmd == "topics") response = cmdTopics();
  else response = failure("unknown command: " + cmd);

  response.set("dirty", dirty_);
  return response.dump();
}

}  // namespace interviewprep

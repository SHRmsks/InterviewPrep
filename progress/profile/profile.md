Language: C++. Reviews 11-09 to 12-02 (75), 12-16 (9), 12-17 (5), 12-20 (6), 12-21 (8), 12-25 (10), 12-26 (10). Labels are my judgement, not measurements. 3 still pending.

Recognition: strong. Solid: tree BFS/DFS/dp, windows (lc76 clean), two pointers, binary search (lc4, lc33, lc74, lc69 clean), prefix/suffix, knapsack, trie, hash grouping, backtracking+memo, design, BST iterator (lc173), grid dp, matrix walk, intervals, cycle detect, BFS steps (lc433), math (lc172). Weak spot: graph/grid "minimize the max".

12-26 batch (10): 8 clean b. lc373 paste 1: no y+1<n bound before push (off-by-one), fixed next paste. lc135 paste 1: two-pass idea right but loop direction crossed with the rule (a[i]=a[i+1]+1 in a left-to-right loop), wrong-state-update; paste 2 right. Their r/y grades often track wall time, not code. lc172 and lc19 they graded y, code was correct (lc19 used a pointer array, O(n) space, not lead/lag).

Recurring flaws:
- wrong-state-update, top overall: lc3699, lc211 (twice), lc756, lc853, lc354, lc1631, lc4, lc909, lc399, lc123, lc135. Ask: what state does the recursion or dp carry, and which row or node do I read? In two-pass loops, match loop direction to the neighbour read.
- missing-piece: lc2593, lc638, lc380, lc212 (old), lc427, lc909 visited. Check each push has its pop, each branch a return, each BFS a visited set.
- Unsure first pastes carry many small bugs. Hand-trace a tiny input (ascending [1,2,3], length 1, j=0) before running; check dp and heap-push bounds.
- library-misuse: end() for back(), % on double, deque front ref then pop, arr[i]= on empty vector, min() with one arg.
- off-by-one: lc3439, lc756, lc3699, lc4, lc123, lc373. wrong-condition: lc638, lc399. overflow: lc2593, lc2680, lc3699; unsigned size() subtraction.

Habits: don't rewrite a working answer (lc69). Seek a hint when stuck over 30 min. Mark BFS seen on push, not pop.

Watch: dp and heap bounds, visited sets, two-pass direction, undo steps, minimax path.
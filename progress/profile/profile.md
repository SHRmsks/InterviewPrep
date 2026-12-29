Language: C++. Reviews 11-09 to 12-27 (~140 judged). Labels are my judgement, not measurements. 3 still pending.

Recognition: strong. Solid: tree BFS/DFS/dp/build, windows, two pointers, binary search (lc300), prefix/suffix, knapsack, trie, hash, backtracking, design, BST iterator, grid dp, flood fill, matrix walk, intervals, cycle detect, BFS steps (lc909 clean now), math, stack, greedy construct, take-or-skip dp, heap top-k, linked-list split, simulation (lc68). Weak spot: graph/grid "minimize the max".

Latest batch (10): 7 clean b, 3 y. lc189 had no k %= n (missed-edge-input, second time). lc50 widened to long long but helper takes int (overflow, correct by luck). lc135 only the left pass was saved, judged y. lc68 paste 1 was lc50 code, so I judged paste 2. Their r/y grades (lc300, lc68, lc50, lc86, lc200, lc105) track wall time or misfiled pastes, not code.

Recurring flaws:
- wrong-state-update, top: lc3699, lc211 x2, lc756, lc853, lc354, lc1631, lc4, lc909, lc399, lc123, lc135. Ask: what state does the recursion or dp carry, and which row or node do I read? In two-pass loops, match loop direction to the neighbour read.
- missing-piece: lc2593, lc638, lc380, lc212, lc427, lc909. Each push needs its pop, each branch a return, each BFS a visited set.
- Unsure first pastes carry many small bugs. Hand-trace a tiny input (length 1, j=0, k>n) before running; check dp and heap bounds.
- library-misuse: end() for back(), % on double, deque front ref then pop, arr[i]= on empty vector, min() with one arg.
- off-by-one: lc3439, lc756, lc3699, lc4, lc123, lc373. wrong-condition: lc638, lc399. overflow: lc2593, lc2680, lc3699, lc50; unsigned size() subtraction. missed-edge-input: lc189 x2.

Habits: don't rewrite a working answer (lc69, lc274). Hint after 30 min stuck. Mark BFS seen on push (lc200 marked on pop: correct, but queues duplicates). Check param types after widening.

Watch: dp and heap bounds, visited sets, two-pass direction, undo steps, minimax path, k mod n, int vs long long params.
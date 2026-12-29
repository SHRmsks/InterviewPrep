I judged 10 of the 13 waiting problems. The other 3 are still pending, and the profile is saved.

- **Clean (7):** lc200, lc105, lc300, lc909, lc68, lc86 and lc215. lc909 is the one to notice. Its visited set was a gap before, and this time it's there and marked on push. My grades are only my read of the code, since I didn't run it.
- **Why some grades looked worse than the code:** your r and y grades on lc300, lc68 and lc50, and your y grades on lc86, lc200 and lc105, mostly come from wall time or a misfiled paste, not from the code. For lc68, paste 1 was lc50's code, so I judged paste 2.
- **lc189:** you didn't reduce `k` mod `n`, so any `k >= n` reads out of bounds. This is the second time this edge has come up.
- **lc50:** you widened to `long long` but `helper` still takes an `int`. `-N` narrows back for `INT_MIN`. It returns the right answer anyway, but only by luck.
- **lc135:** only the left-to-right pass was saved, so I graded the fragment y.
- **lc200:** it marks cells visited when popped, not when pushed. It's correct, but cells get queued more than once.

Across these, the recurring slips were a missing edge case (`k` mod `n`) and an integer type that didn't match after widening. The patterns themselves held up.
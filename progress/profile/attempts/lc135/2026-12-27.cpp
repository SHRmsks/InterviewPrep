// ── Paste 1 at 10:36 ──
 for (int i =1 ; i< ratings.size(); i++){
            if (ratings[i]> ratings[i-1])
                dp[i] = dp[i-1]+1; 
        }

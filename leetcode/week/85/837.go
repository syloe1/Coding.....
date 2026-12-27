// https://leetcode.cn/problems/new-21-game/description/
func new21Game(n int, k int, maxPts int) float64 {
	if k == 0 || n >= k+maxPts-1 {
		return 1.0
	}
	/*
	 	dp[i] 最终到达分数 i 的概率。
		ans = sigma dp[i]  for i from k to n
		当前i分， 下一次到i + 1, i + 2... i + maxPts
		古典概率 P  = i / maxPts
		dp[i] = (dp[i-1] + dp[i-2] + ... dp[i-maxPts]) / maxPts
		一开始就在 0 分，概率为 1。 dp[0] = 1

		optimize:
		dp[i] = (dp[i-1] + dp[i-2] + ... dp[i-maxPts]) / maxPts
		dp[i+1] = (dp[i] + dp[i-1] + dp[i-2] + ... dp[i-maxPts + 1]) / maxPts
	 			=(dp[i-1] + dp[i-2] + ... dp[i-(maxPts-1)] ) / maxPts
	 	计算窗口新增了dp[i]  减少了dp[i-maxPts]
		win  当前可以转移到下一个分数的所有概率之和。
	*/
	dp := make([]float64, n+1)
	dp[0] = 1.0
	win := 1.0
	ans := 0.0
	for i := 1; i <= n; i++ {
		dp[i] = win / float64(maxPts)
		if i >= k {
			ans += dp[i]
		} else {
			win += dp[i]
		}
		if i-maxPts >= 0 && i-maxPts < k {
			win -= dp[i-maxPts]
		}
	}
	return ans
}

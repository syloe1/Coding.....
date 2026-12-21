// https://leetcode.cn/problems/longest-subsequence-with-prime-differences-i/description/
/*
`dp[r]` = **选出来的好子序列，最后那个元素刚好是下标 r 的元素**，这个子序列最长能有多长。

只要只拿 `nums[r]` 自己，它本身就是合法好子序列，所以一开始：
dp[r] = 1
现在我们看 `r`，想看看能不能接在前面某个 `l` 的后面：

- `l` 在 `r` 左边：`l < r`
- 间隔 `r - l` 必须是质数（题目要求相邻选中元素下标差是质数）
- `dp[l]` 是以 `l` 结尾的最长好子序列长度；我们在它后面再加一个 `r`，新长度就是 `dp[l] + 1`
dp[r] = max(dp[r], dp[l] + 1)
*/
func isPrime(x int) bool {
	if x < 2 {
		return false
	}
	for i := 2; i*i <= x; i++ {
		if x%i == 0 {
			return false
		}
	}
	return true
}
func longestGoodSubsequence(nums []int) int {
	n := len(nums)
	dp := make([]int, n)
	for i := range dp {
		dp[i] = 1
	}
	ans := 1
	// 子序列右端点
	for r := 0; r < n; r++ {
		for l := 0; l < r; l++ {
			if isPrime(r - l) {
				if dp[l]+1 > dp[r] {
					dp[r] = dp[l] + 1
				}
			}
		}
		if dp[r] > ans {
			ans = dp[r]
		}
	}
	return ans
}
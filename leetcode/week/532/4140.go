// https://leetcode.cn/problems/count-pairs-with-equal-digit-sum-and-index-gap/description/
func sum(x int) int {
	s := 0
	for x > 0 {
		s += x % 10
		x /= 10
	}
	return s
}

// cnt key=数位和， value = 数位和收集到的数字个数
func countPairs(nums []int, d int) int64 {
	cnt := make(map[int]int)
	ans := 0
	n := len(nums)
	for j := 0; j < n; j++ {
		//下标 j - d 变成合法i
		//当我们固定右端点 `j`，能拿来配对的 `i` 只能是下标 `0, 1, ..., j-d` 这些。
		// j 足够大， j - d就是合法i
		if j-d >= 0 {
			s := sum(nums[j-d])
			cnt[s]++
		}
		// `cnt` 里面全是满足 `i ≤ j-d` 的候选 i。
		// `cnt[sj]` 就是：已经解锁的 i 里面，数位和等于当前 `nums[j]` 的数量。
		sj := sum(nums[j])
		// `cnt[sum] = k` 含义：有 `k` 个合法的 i，它们的数位和等于 `sum`。
		ans += cnt[sj]
	}
	return int64(ans)
}

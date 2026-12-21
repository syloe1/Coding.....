// https://leetcode.cn/problems/count-subarrays-with-exactly-two-equal-endpoints/description/
/*
子数组 `[l, r]` 有效 ⇔ `nums[l] = nums[r] = x`，并且 `x` 在 `[l, r]` 里恰好出现两次。
x出现的下标数组pos = {p0, p1 ,.... }
只有相邻的才能贡献。 一个下标数组贡献 len(pos) - 1
*/
func countSubarrays(nums []int) int {
	cnt := map[int][]int{}
	for idx, v := range nums {
		cnt[v] = append(cnt[v], idx)
	}
	// 每个x都有一个下标数组pos， 贡献len(pos) - 1
	ans := 0
	for _, ps := range cnt {
		ans += len(ps) - 1
	}
	return ans
}
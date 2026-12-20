// https://leetcode.cn/problems/sum-of-subarray-extremum-ratios-iii/description/
// 核心思路：数学性质转化 + 连续分组
//
// 1. 对于正整数数组，子数组满足：
//      1 <= mn <= mx
//
// 2. 因为题目要求向下取整，所以：
//      floor(mn / mx) = 1  当且仅当 mn == mx
//      floor(mn / mx) = 0  当 mn < mx
//
// 3. 因为 mn == mx 意味着子数组中的所有元素都相等，
//    所以原问题等价于：统计数组中所有元素相等的连续子数组数量。
//
// 4. 将数组划分为若干个连续的相同元素区间。
//    假设某个区间长度为 k，那么其中所有非空连续子数组的数量为：
//      k * (k + 1) / 2
//
// 5. 累加每个区间的贡献即可。
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
func extremumRatioSum(nums []int) int64 {
	var ans int64
	n := len(nums)
	for i := 0; i < n; {
		j := i
		for j < n && nums[j] == nums[i] {
			j++ // [i, j)
			// len = j - 1 - i  + 1 = j - i
		}
		k := int64(j - i)
		ans += k * (k + 1) / 2
		i = j
	}
	return ans
}
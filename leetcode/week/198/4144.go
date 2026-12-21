// https://leetcode.cn/problems/sum-of-subarray-extremum-ratios-i/description/

func extremumRatioSum(nums []int) float64 {
	n := len(nums)
	var sum float64
	// 枚举子数组两个端点
	for i := 0; i < n; i++ {
		mn, mx := nums[i], nums[i]
		for j := i; j < n; j++ {
			if nums[j] < mn {
				mn = nums[j]
			}
			if nums[j] > mx {
				mx = nums[j]
			}
			sum += float64(mx) / float64(mn)
		}
	}
	return sum
}
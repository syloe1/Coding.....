
// https://leetcode.cn/problems/count-good-arrays/
//
// 动态规划：
//
// 1. 状态定义：
// f[i][j] 表示处理 nums[0:i+1] 这个前缀，且 nums[i] 最终取值为 j 时，
// 能构成的不同好数组的数量。
//
// 2. 状态转移：
// 由于相邻元素的绝对差至多为 1，
// 所以当前位置取 j 时，前一个位置只能取 j-1、j 或 j+1。
// 三种情况互斥，根据加法原理：
// f[i][j] = f[i-1][j-1] + f[i-1][j] + f[i-1][j+1]
//
// 3. 初始化：
// 当 i == 0 时，数组只有一个元素，任意合法取值都能构成好数组。
// f[0][j] = 1，1 <= j <= nums[0]
//
// 4. 最终答案：
// 最后一个元素可以取 [1, nums[n-1]] 中的任意值，
// 因此将最后一行所有合法状态累加：
// ans = sum(f[n-1][j])，1 <= j <= nums[n-1]
//
// 5. 复杂度：
// 设 M = max(nums)，时间复杂度 O(n*M)，空间复杂度 O(n*M)。

func countGoodArrays(nums []int) (ans int) {
	const mod = 1000000007
	n := len(nums)
	mx := slices.Max(nums)
	// f[i][j] 表示在 nums[i] 改成 j 的情况下，从前缀 nums[0,i] 中可以得到的好子数组的个数。
	// f[0][j] = 1, 1 <= j <= nums[0]
	f := make([][]int, n)
	for i := range f {
		f[i] = make([]int, mx+2)
	}

	for j := 1; j <= nums[0]; j++ {
		f[0][j] = 1
	}

	for i := 1; i < n; i++ {
		x := nums[i]
		for j := 1; j <= x; j++ {
			f[i][j] = (f[i-1][j-1] +
				f[i-1][j] +
				f[i-1][j+1]) % mod
		}
	}

	for j := 1; j <= nums[n-1]; j++ {
		ans = (ans + f[n-1][j]) % mod
	}

	return ans
}

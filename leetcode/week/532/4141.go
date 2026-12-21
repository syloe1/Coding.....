// https://leetcode.cn/problems/longest-subsequence-with-prime-differences-ii/description/
package main

import "slices"

const N = 10000001

// np[k] = true 代表k是合数
var np = [N]bool{true, true}

func init() {
	for i := 2; i*i < N; i++ {
		if !np[i] { // np[i] 是质数
			for j := i * i; j < N; j += i {
				np[j] = true
			}
		}
	}
}
func longestGoodSubsequence(nums []int) int {
	// f[i] 以nums[i]为结尾的最长好子序列长度
	f := make([]int, len(nums))
	for i, x := range nums {
		f[i] = 1
		// j < i &&
		for j, y := range nums[:i] {
			// 差值是质数
			if !np[abs(x-y)] {
				// 如果可以接在j后面， f[j] + 1
				f[i] = max(f[i], f[j]+1)
			}
		}
	}
	return slices.Max(f)
}
func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}

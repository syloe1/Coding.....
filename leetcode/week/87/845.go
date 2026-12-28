// https://leetcode.cn/problems/longest-mountain-in-array/description/
/*
- left：当前山脉的起点。
- i：当前遍历位置。
- ans：目前找到的最长山脉长度。
寻找上坡
for i < n && arr[i] > arr[i-1] {
    i++
}  1 4 7 5 3 6 i在5位置
寻找下标
for i < n && arr[i] < arr[i-1] {
    i++
}  i在6位置。 i-1是左边山脚
  (i-1)-l+1 = i - l
*/
func longestMountain(arr []int) int {
	n := len(arr)
	ans := 0
	i := 1
	for i < n {
		// 如果不是上坡， 跳过
		if arr[i] <= arr[i-1] {
			i++
			continue
		}
		// 找到上坡结束的位置（
		up := 0
		for i < n && arr[i] > arr[i-1] {
			up++
			i++
		}
		// 找到下坡结束的位置
		down := 0
		for i < n && arr[i] < arr[i-1] {
			down++
			i++
		}
		// 必须同时存在上坡和下坡
		// up + down是树的左右边，
		// 我们求点数， 边数 + 1
		if up > 0 && down > 0 {
			ans = max(ans, up+down+1)
		}
	}
	return ans
}
// https://leetcode.cn/problems/positions-of-large-groups/description/
/*
双指针去枚举左右端点
*/
func largeGroupPositions(s string) [][]int {
	ans := make([][]int, 0)
	n := len(s)
	l := 0
	for l < n {
		r := l
		for r < n && s[r] == s[l] {
			r++
		}
		if r-l >= 3 {
			ans = append(ans, []int{l, r - 1})
		}
		l = r
	}
	return ans
}
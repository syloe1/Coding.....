// https://leetcode.cn/problems/total-character-score/description/
func calculateScore(word string, chars string, limits []int) int {
	cnt := make([]int, 26)
	for _, c := range word {
		cnt[c-'a']++
	}
	ans := 0
	for i, c := range chars {
		idx := c - 'a'
		ans += min(cnt[idx], limits[i])
	}
	return ans
}
func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}
// https://leetcode.cn/problems/count-unique-characters-of-all-substrings-of-a-given-string/solutions/1804144/by-endlesscheng-ko4z/
/*
原来是：
- 枚举每个子串。
- 统计这个子串有多少个唯一字符。
现在改成：
- 枚举每个字符的位置。
- 统计有多少个子串能让这个位置上的字符成为唯一字符。
贡献法
prev[i] < l <= i ,, i-(prev[i]+1)+1 = i-prev[i]
 next[i]>  r >= i.. next[i]-1-i+1 = next[i]-i
(i- prev)(next - i)
*/
func uniqueLetterString(s string) int {
	n := len(s)
	var pos [26][]int
	for i := 0; i < 26; i++ {
		pos[i] = append(pos[i], -1)
	}
	for i := 0; i < n; i++ {
		c := s[i] - 'A'
		pos[c] = append(pos[c], i)
	}
	for i := 0; i < 26; i++ {
		pos[i] = append(pos[i], n)
	}
	ans := 0
	for c := 0; c < 26; c++ {
		//依次选中 A 的每一次出现，然后找到它前面和后面的 A。
		for j := 1; j < len(pos[c])-1; j++ {
			prev := pos[c][j-1]
			cur := pos[c][j]
			next := pos[c][j+1]

			ans += (cur - prev) * (next - cur)
		}
	}
	return ans
}
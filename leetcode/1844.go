// https://leetcode.cn/problems/replace-all-digits-with-characters/?envType=daily-question&envId=2026-12-13

func replaceDigits(s string) string {
	n := len(s)
	ans := make([]byte, n)
	for i := 0; i < n; i++ {
		if i%2 == 0 {
			ans[i] = s[i]
		} else {
			offset := s[i] - '0'
			ans[i] = s[i-1] + offset
		}
	}
	return string(ans)
}
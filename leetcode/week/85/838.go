// https://leetcode.cn/problems/push-dominoes/description/
/*
R...R   -> RRRRR
R...L -> RR.LL
L...L -> LLLLL
L...R -> L...R
只需要找到每一段连续的 .，然后判断它左右两侧的骨牌状态。
- left：左侧最近一张非 . 的骨牌位置。
- right：右侧最近一张非 . 的骨牌位置。
两端加一个虚拟L R
L  string  R 这样开头末尾就处理了。。
*/
func pushDominoes(dominoes string) string {
	s := []byte("L" + dominoes + "R")

	l := 0
	/*
		s
		0 - n-1
		L s
		0 1 - n
		L s    R
		0 1 n  n+1
	*/
	//右边界可以枚举到R
	for r := 1; r < len(s); r++ {
		if s[r] == '.' {
			continue
		}

		left, right := l+1, r-1

		if s[l] == s[r] {
			// R...R 或 L...L
			for i := left; i <= right; i++ {
				s[i] = s[l]
			}
		} else if s[l] == 'R' && s[r] == 'L' {
			// R...L
			for left < right {
				s[left] = 'R'
				s[right] = 'L'
				left++
				right--
			}
		}

		// L...R 不需要处理
		l = r
	}

	return string(s[1 : len(s)-1])
}

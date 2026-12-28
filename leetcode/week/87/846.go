// https://leetcode.cn/problems/hand-of-straights/
/*
数字x有y张， 要放在y个分组。 因为每个分组， 需要连续。
排序， 先用小数字
*/
func isNStraightHand(hand []int, groupsize int) bool {
	if len(hand)%groupsize != 0 {
		return false
	}
	cnt := make(map[int]int)
	for _, v := range hand {
		cnt[v]++
	}
	sort.Ints(hand)

	for _, x := range hand {
		if cnt[x] == 0 {
			continue
		}
		//分y组
		//x 有几张，就要从 x、x+1、x+2... 中各拿走几张
		y := cnt[x]
		for j := 0; j < groupsize; j++ {
			if cnt[x+j] < y {
				return false
			}
			cnt[x+j] -= y
		}
	}
	return true
}
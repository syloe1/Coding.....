// https://leetcode.cn/problems/loud-and-rich/
/*
[a, b] === b->a
反向建图 遍历 从 x 出发，应该能够访问所有比他有钱的人。
在所有不少于 person x 有钱的人中，最安静的那个人的编号。
*/
func loudAndRich(richer [][]int, quiet []int) []int {
	n := len(quiet)
	// 建图: x -> 比 x有钱的人
	// 从树的叶子节点反向 建图
	gra := make([][]int, n)
	for _, r := range richer {
		a, b := r[0], r[1]
		gra[b] = append(gra[b], a)
	}
	// ans[x] 表示 x 对应的最安静的人
	ans := make([]int, n)
	vs := make([]bool, n)
	var dfs func(int) int
	dfs = func(x int) int {
		if vs[x] {
			return ans[x]
		}
		// 因为是不小于， 所以等于是 ok的
		// 最差情况下，自己就是最安静的人
		ans[x] = x
		for _, y := range gra[x] {
			candidate := dfs(y)
			if quiet[candidate] < quiet[ans[x]] {
				ans[x] = candidate
			}
		}
		vs[x] = true
		return ans[x]
	}
	for i := 0; i < n; i++ {
		dfs(i)
	}
	return ans
}
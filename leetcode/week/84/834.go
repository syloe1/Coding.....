// https://leetcode.cn/problems/sum-of-distances-in-tree/
// 树上换根 换根dp
/*
 普通树形dp
	- 子树大小
	- 子树最大路径和
	- 树的直径
 换根dp
	- 父节点推导子节点
ans[0] = dist(0, i) for i from 0 to n
每个点 O(n) 全部 O(n^2)
- 当前节点是父节点 \(u\)
- 子节点是 \(v\)
- \(size[v]\) 表示以 \(v\) 为根的子树节点数量
- 整棵树有 \(n\) 个节点

u->v 的时候， v 的子树内部节点  这些节点距离起点减少了 1。 -size[v]
			v 子树外部的节点  这些节点距离起点增加了 1。 + (n - size[v])
ans[v] = ans[u] + n - 2 * size[v]
*/
/*
- 第一次 DFS：计算每个节点的子树大小 size，同时计算 answer[0]。
- 第二次 DFS：利用换根公式计算其他节点的答案。
根节点深度是    0
*/
package main

func sumOfDistancesInTree(n int, edges [][]int) []int {
	gra := make([][]int, n)
	for _, e := range edges {
		u, v := e[0], e[1]
		gra[u] = append(gra[u], v)
		gra[v] = append(gra[v], u)
	}
	size := make([]int, n)
	ans := make([]int, n)
	// 第一次 DFS：计算子树大小，以及 answer[0]
	var dfs1 func(u, par, depth int)
	dfs1 = func(u, par, depth int) {
		// 子树至少包含自己
		size[u] = 1
		ans[0] += depth
		for _, v := range gra[u] {
			if v == par {
				continue
			}
			dfs1(v, u, depth+1)
			size[u] += size[v]
		}
	}
	dfs1(0, -1, 0)
	//  第二次 DFS：换根 DP
	var dfs2 func(u, par int)
	dfs2 = func(u, par int) {
		for _, v := range gra[u] {
			if v == par {
				continue
			}

			ans[v] = ans[u] + n - 2*size[v]

			dfs2(v, u)
		}
	}

	dfs2(0, -1)
	return ans
}

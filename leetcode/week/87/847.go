// https://leetcode.cn/problems/shortest-path-visiting-all-nodes/description/
/*
判断节点i是否访问 mask & (1 << i) != 0
访问结点i  mask |= (1 << i)
判断有没有全访问 mask == (1 << n) - 1
*/
func shortestPathLength(graph [][]int) int {
	n := len(graph)
	target := (1 << n) - 1
	type State struct {
		node int
		mask int
	}
	queue := make([]State, 0)
	/*
		- vs[node][mask]
		- node：当前所在节点。
		- mask：已经访问过的所有节点。
	*/
	vs := make([][]bool, n)
	for i := range vs {
		vs[i] = make([]bool, 1<<n)
	}
	//all node as ST
	for i := 0; i < n; i++ {
		mask := 1 << i
		queue = append(queue, State{
			node: i,
			mask: mask,
		})
		vs[i][mask] = true
	}

	//多源BFS

	// BFS
	st := 0

	for head := 0; head < len(queue); {
		size := len(queue) - head

		// 按层遍历
		for i := 0; i < size; i++ {
			cur := queue[head]
			head++

			// 已经访问所有节点
			if cur.mask == target {
				return st
			}

			// 遍历当前节点的邻居
			for _, next := range graph[cur.node] {
				newMask := cur.mask | (1 << next)

				if vs[next][newMask] {
					continue
				}

				vs[next][newMask] = true

				queue = append(queue, State{
					node: next,
					mask: newMask,
				})
			}
		}

		st++
	}

	return -1
}



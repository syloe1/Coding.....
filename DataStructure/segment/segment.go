package segment

/*
线段树节点 保存
		负责的区间 [l, r]
		区间对应的统计信息， 区间和
区间划分 mid = (l+r)/2
	[l, mid]  [mid+1,r]
当前节点 node 左孩子 node * 2
			 右孩子 node * 2 + 1
因为一棵包含 n 个叶子节点的二叉线段树，节点总数不会超过 4*n。这是一个方便且安全的常用分配方式。
*/
/*
对于区间问题， tree[node] = tree[left] + tree[right]
1. Build：构建线段树。
2. Update：修改某个位置的值。
3. Query：查询某个区间的和。
*/
type SegmentTree struct {
	n    int
	tree []int
}

func NewSegmentTree(nums []int) *SegmentTree {
	n := len(nums)
	st := &SegmentTree{
		n:    n,
		tree: make([]int, 4*n),
	}
	if n > 0 {
		st.build(1, 0, n-1, nums)
	}
	return st
}
func (st *SegmentTree) build(node, l, r int, nums []int) {
	// 叶子节点
	if l == r {
		st.tree[node] = nums[l]
		return
	}
	mid := l + (r-l)/2
	// build Left Tree
	st.build(node*2, l, mid, nums)
	// build Right Tree
	st.build(node*2+1, mid+1, r, nums)
	// 合并左右子树的信息
	st.tree[node] = st.tree[node*2] + st.tree[node*2+1]
	// 先构建左右孩子，再计算当前节点。
	// 自底向上的信息合并
}

// 单点修改
// 我们不需要重新构建整棵树，只需要找到包含下标 2 的叶子节点，然后沿着递归返回路径更新父节点。
func (st *SegmentTree) update(node, l, r, idx, val int) {
	// 找到目标叶子节点
	if l == r {
		st.tree[node] = val
		return
	}
	mid := l + (r-l)/2
	if idx <= mid {
		st.update(node*2, l, mid, idx, val)
	} else {
		st.update(node*2+1, mid+1, r, idx, val)
	}
	// 回溯时更新父节点
	//因为叶子节点改变了，所有包含这个叶子节点的祖先节点的区间和也会发生变化
	st.tree[node] = st.tree[node*2] + st.tree[node*2+1]
}

// 区间查询
/*
1.  区间被完全包含在查询区间
2. 部分合并
3. 没有交集 查询的是区间和，没有交集就贡献 0
查 [1, 4] 当前L 1 R 2
ql l r qr
*/
// 区间查询：[ql, qr]
func (st *SegmentTree) Query(ql, qr int) int {
	if st.n == 0 || ql < 0 || qr >= st.n || ql > qr {
		return 0
	}

	return st.query(1, 0, st.n-1, ql, qr)
}
func (st *SegmentTree) query(node, l, r, ql, qr int) int {
	// 3 没交集
	if qr < l || r < ql {
		return 0
	}
	// 1 完全包含
	if ql <= l && r <= qr {
		return st.tree[node]
	}
	// 2 部分交集
	mid := l + (r-l)/2
	lSum := st.query(node*2, l, mid, ql, qr)
	rSum := st.query(node*2+1, mid+1, r, ql, qr)
	return lSum + rSum
}

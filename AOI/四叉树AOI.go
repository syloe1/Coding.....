package main

import (
	"fmt"
)

// AOIEntity 场景实体
type AOIEntity struct {
	ID int
	X  float64
	Y  float64
}

// Rect 包围盒
type Rect struct {
	MinX, MinY float64
	MaxX, MaxY float64
}

func (r Rect) Contains(x, y float64) bool {
	return x >= r.MinX && x <= r.MaxX && y >= r.MinY && y <= r.MaxY
}

func (r Rect) Intersects(other Rect) bool {
	return !(r.MaxX < other.MinX || r.MinX > other.MaxX ||
		r.MaxY < other.MinY || r.MinY > other.MaxY)
}

// QuadTree 四叉树节点
type QuadTree struct {
	bound          Rect
	cap            int // 节点最多容纳实体数量
	ents           []*AOIEntity
	divided        bool
	nw, ne, sw, se *QuadTree
}

func NewQuadTree(bound Rect, cap int) *QuadTree {
	return &QuadTree{
		bound: bound,
		cap:   cap,
		ents:  make([]*AOIEntity, 0, cap),
	}
}

func (qt *QuadTree) subdivide() {
	qt.divided = true
	midX := (qt.bound.MinX + qt.bound.MaxX) / 2
	midY := (qt.bound.MinY + qt.bound.MaxY) / 2

	qt.nw = NewQuadTree(Rect{qt.bound.MinX, qt.bound.MinY, midX, midY}, qt.cap)
	qt.ne = NewQuadTree(Rect{midX, qt.bound.MinY, qt.bound.MaxX, midY}, qt.cap)
	qt.sw = NewQuadTree(Rect{qt.bound.MinX, midY, midX, qt.bound.MaxY}, qt.cap)
	qt.se = NewQuadTree(Rect{midX, midY, qt.bound.MaxX, qt.bound.MaxY}, qt.cap)
}

func (qt *QuadTree) Insert(e *AOIEntity) bool {
	if !qt.bound.Contains(e.X, e.Y) {
		return false
	}
	if len(qt.ents) < qt.cap {
		qt.ents = append(qt.ents, e)
		return true
	}
	if !qt.divided {
		qt.subdivide()
	}
	if qt.nw.Insert(e) {
		return true
	}
	if qt.ne.Insert(e) {
		return true
	}
	if qt.sw.Insert(e) {
		return true
	}
	if qt.se.Insert(e) {
		return true
	}
	return false
}

// Query 查询指定矩形范围内所有实体
func (qt *QuadTree) Query(search Rect, out *[]*AOIEntity) {
	if !qt.bound.Intersects(search) {
		return
	}
	for _, e := range qt.ents {
		if search.Contains(e.X, e.Y) {
			*out = append(*out, e)
		}
	}
	if !qt.divided {
		return
	}
	qt.nw.Query(search, out)
	qt.ne.Query(search, out)
	qt.sw.Query(search, out)
	qt.se.Query(search, out)
}

// RangeQuery 圆形范围查询（AOI视野）
func (qt *QuadTree) RangeQuery(cx, cy, radius float64) []*AOIEntity {
	search := Rect{
		MinX: cx - radius,
		MinY: cy - radius,
		MaxX: cx + radius,
		MaxY: cy + radius,
	}
	var list []*AOIEntity
	qt.Query(search, &list)
	res := make([]*AOIEntity, 0)
	r2 := radius * radius
	for _, e := range list {
		dx := e.X - cx
		dy := e.Y - cy
		if dx*dx+dy*dy <= r2 {
			res = append(res, e)
		}
	}
	return res
}

// Remove 简单实现：全树遍历删除（高性能版本需要实体持有节点指针）
func (qt *QuadTree) Remove(target *AOIEntity) bool {
	if !qt.bound.Contains(target.X, target.Y) {
		return false
	}
	for i, e := range qt.ents {
		if e.ID == target.ID {
			qt.ents = append(qt.ents[:i], qt.ents[i+1:]...)
			return true
		}
	}
	if !qt.divided {
		return false
	}
	if qt.nw.Remove(target) {
		return true
	}
	if qt.ne.Remove(target) {
		return true
	}
	if qt.sw.Remove(target) {
		return true
	}
	if qt.se.Remove(target) {
		return true
	}
	return false
}

func main() {
	// 地图范围 [-100, -100] ~ [100, 100]，每个节点最多4个实体
	tree := NewQuadTree(Rect{-100, -100, 100, 100}, 4)
	ents := []*AOIEntity{
		{ID: 1, X: 10, Y: 10},
		{ID: 2, X: 12, Y: 11},
		{ID: 3, X: 50, Y: 50},
		{ID: 4, X: 11, Y: 9},
		{ID: 5, X: -20, Y: -30},
	}
	for _, e := range ents {
		tree.Insert(e)
	}

	// 查询 (10,10) 半径5以内
	view := tree.RangeQuery(10, 10, 5)
	fmt.Println("四叉树 AOI 视野内实体：")
	for _, v := range view {
		fmt.Printf("id:%d, x:%.2f y:%.2f\n", v.ID, v.X, v.Y)
	}

	// 移动实体示例：先删再插（高性能版不要这样）
	moveEnt := &AOIEntity{ID: 1, X: 10, Y: 10}
	tree.Remove(moveEnt)
	moveEnt.X, moveEnt.Y = 60, 60
	tree.Insert(moveEnt)
	fmt.Println("移动后查询(60,60)半径10：")
	for _, v := range tree.RangeQuery(60, 60, 10) {
		fmt.Printf("id:%d, x:%.2f y:%.2f\n", v.ID, v.X, v.Y)
	}
}

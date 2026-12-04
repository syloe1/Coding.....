package main

import (
	"fmt"
	"math"
)

// CrossEntity 十字链表节点
type CrossEntity struct {
	ID int
	X  float64
	Y  float64
	// 网格坐标
	cellX int
	cellY int
	// 行链表（同cellY）
	rowPrev, rowNext *CrossEntity
	// 列链表（同cellX）
	colPrev, colNext *CrossEntity
}

// CrossLinkAOI 十字链表管理器
type CrossLinkAOI struct {
	cellSize float64
	// grid[cellY][cellX] = (行头，列头)
	grid map[int]map[int]*CellHead
}

type CellHead struct {
	rowHead *CrossEntity
	colHead *CrossEntity
}

func NewCrossLinkAOI(cellSize float64) *CrossLinkAOI {
	return &CrossLinkAOI{
		cellSize: cellSize,
		grid:     make(map[int]map[int]*CellHead),
	}
}

func (a *CrossLinkAOI) getCellIdx(x, y float64) (int, int) {
	cx := int(math.Floor(x / a.cellSize))
	cy := int(math.Floor(y / a.cellSize))
	return cx, cy
}

func (a *CrossLinkAOI) getOrCreateCell(cx, cy int) *CellHead {
	ymap, ok := a.grid[cy]
	if !ok {
		ymap = make(map[int]*CellHead)
		a.grid[cy] = ymap
	}
	ch, ok := ymap[cx]
	if !ok {
		ch = &CellHead{}
		ymap[cx] = ch
	}
	return ch
}

// Insert 插入实体
func (a *CrossLinkAOI) Insert(e *CrossEntity) {
	cx, cy := a.getCellIdx(e.X, e.Y)
	e.cellX, e.cellY = cx, cy
	cell := a.getOrCreateCell(cx, cy)

	// 插入行链表（头插）
	if cell.rowHead != nil {
		e.rowNext = cell.rowHead
		cell.rowHead.rowPrev = e
	}
	cell.rowHead = e

	// 插入列链表（头插）
	if cell.colHead != nil {
		e.colNext = cell.colHead
		cell.colHead.colPrev = e
	}
	cell.colHead = e
}

// Remove 从链表摘除实体
func (a *CrossLinkAOI) Remove(e *CrossEntity) {
	cx, cy := e.cellX, e.cellY
	ymap, ok := a.grid[cy]
	if !ok {
		return
	}
	cell, ok := ymap[cx]
	if !ok {
		return
	}

	// 摘除行
	if e.rowPrev != nil {
		e.rowPrev.rowNext = e.rowNext
	} else {
		cell.rowHead = e.rowNext
	}
	if e.rowNext != nil {
		e.rowNext.rowPrev = e.rowPrev
	}
	// 摘除列
	if e.colPrev != nil {
		e.colPrev.colNext = e.colNext
	} else {
		cell.colHead = e.colNext
	}
	if e.colNext != nil {
		e.colNext.colPrev = e.colPrev
	}
	// 清空指针，防止野引用
	e.rowPrev, e.rowNext = nil, nil
	e.colPrev, e.colNext = nil, nil
}

// Move 实体移动
func (a *CrossLinkAOI) Move(e *CrossEntity, newX, newY float64) {
	oldCx, oldCy := e.cellX, e.cellY
	newCx, newCy := a.getCellIdx(newX, newY)
	e.X, e.Y = newX, newY
	if oldCx == newCx && oldCy == newCy {
		return
	}
	a.Remove(e)
	a.Insert(e)
}

// RangeQuery 圆形AOI查询
func (a *CrossLinkAOI) RangeQuery(cx, cy, radius float64) []*CrossEntity {
	res := make([]*CrossEntity, 0)
	r2 := radius * radius
	minCx, minCy := a.getCellIdx(cx-radius, cy-radius)
	maxCx, maxCy := a.getCellIdx(cx+radius, cy+radius)

	for y := minCy; y <= maxCy; y++ {
		ymap, ok := a.grid[y]
		if !ok {
			continue
		}
		for x := minCx; x <= maxCx; x++ {
			cell, ok := ymap[x]
			if !ok || cell.rowHead == nil {
				continue
			}
			// 遍历行链表
			iter := cell.rowHead
			for iter != nil {
				dx := iter.X - cx
				dy := iter.Y - cy
				if dx*dx+dy*dy <= r2 {
					res = append(res, iter)
				}
				iter = iter.rowNext
			}
		}
	}
	return res
}

func main() {
	// 格子大小 10
	aoi := NewCrossLinkAOI(10.0)
	ents := []*CrossEntity{
		{ID: 1, X: 10, Y: 10},
		{ID: 2, X: 12, Y: 11},
		{ID: 3, X: 50, Y: 50},
		{ID: 4, X: 11, Y: 9},
		{ID: 5, X: -20, Y: -30},
	}
	for _, e := range ents {
		aoi.Insert(e)
	}

	view := aoi.RangeQuery(10, 10, 5)
	fmt.Println("十字链表 AOI 视野内实体：")
	for _, v := range view {
		fmt.Printf("id:%d, x:%.2f y:%.2f\n", v.ID, v.X, v.Y)
	}

	// 移动测试
	aoi.Move(ents[0], 60, 60)
	fmt.Println("移动后查询(60,60)半径10：")
	for _, v := range aoi.RangeQuery(60, 60, 10) {
		fmt.Printf("id:%d, x:%.2f y:%.2f\n", v.ID, v.X, v.Y)
	}
}

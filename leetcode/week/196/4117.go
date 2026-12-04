/*
给你三个整数 a、b 和 c。

你可以执行以下操作 任意 次（包括零次）：

选择三个整数中的一个，并将其 替换 为另外两个整数之和。另外两个整数保持不变。
三个整数的 极差 定义为 最大值 与 最小值 之差。

返回执行任意次操作后可以得到的 最小极差。
*/
package main

import "sort"

func minRange(A int, b int, c int) int {
	a := []int{A, b, c}
	sort.Ints(a)
	x, y, z := a[0], a[1], a[2]
	op1 := z - x
	op2 := y
	if op2 < op1 {
		return op2
	}
	return op1
}

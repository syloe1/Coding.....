// https://ac.nowcoder.com/acm/contest/85687/D
/*
a1 * a2 = a
b1 * b2 = c
a1 * b2 + a2 * b1 = b
枚举 a的正因子a1,   a2 = a / a1
枚举 c的正因子 b1,  b2 = b / b1
校验一下  a1 * b2 + a2 * b1 = b
*/
package main

import (
	"bufio"
	"fmt"
	"os"
)

func get(n int64) []int64 {
	if n < 0 {
		n = -n
	}
	var nums []int64
	for i := int64(1); i*i <= n; i++ {
		if n%i == 0 {
			nums = append(nums, i)
			if i != n/i {
				nums = append(nums, n/i)
			}
		}
	}
	/*
		压入负因子， 6
			正因子 1 6 2 3
			负因子 -1 -6 -2 -3
	*/
	cnt := len(nums)
	for i := 0; i < cnt; i++ {
		nums = append(nums, -nums[i])
	}
	return nums
}
func solve(a, b, c int64) {
	//axx + bx = (1 * x + 0)(ax + b)
	if c == 0 {
		fmt.Println(1, 0, a, b)
		return
	}
	da := get(a)
	dc := get(c)
	for _, a1 := range da {
		a2 := a / a1
		for _, b1 := range dc {
			b2 := c / b1
			if a1*b2+a2*b1 == b {
				fmt.Println(a1, b1, a2, b2)
				return
			}
		}
	}
	fmt.Println("NO")
}
func main() {
	in := bufio.NewReader(os.Stdin)
	var t int
	fmt.Fscan(in, &t)
	for ; t > 0; t-- {
		var a, b, c int64
		fmt.Fscan(in, &a, &b, &c)
		solve(a, b, c)
	}
}

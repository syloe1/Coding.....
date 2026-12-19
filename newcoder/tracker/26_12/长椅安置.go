// https://www.nowcoder.com/practice/35ed6ac93abc43e39fe2fe3fb49ee9fc?channelPut=tracker2

package main

import (
	"fmt"
	"math/big"
)

func main() {
	var n int
	fmt.Scan(&n)

	// 计算 C(n, 5)
	c := new(big.Int).Binomial(int64(n), 5)

	// ans = C(n, 5)² * 120
	ans := new(big.Int).Mul(c, c)
	ans.Mul(ans, big.NewInt(120))

	fmt.Println(ans)
}

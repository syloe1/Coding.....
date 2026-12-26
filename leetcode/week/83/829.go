// https://leetcode.cn/problems/consecutive-numbers-sum/description/
/*
 想前缀和， k个数 a a+1... a+k-1
 k(2a+k-1) = 2n
 a = (2n/k-k+1)/2
condition1:	2n mod k = 0
condition2: 2n/k-k+1/2>=1
		2n/k >= k + 1
		2n >= k(k+1) , k<sqrt(n)
		(2n/k-k+1) % 2 = 0
*/
func consecutiveNumbersSum(n int) int {
	ans := 0
	for k := 1; k*(k+1) <= 2*n; k++ {
		if (2*n)%k == 0 && (2*n/k-k+1)%2 == 0 {
			ans++
		}
	}
	return ans
}

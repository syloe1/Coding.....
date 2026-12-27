// https://leetcode.cn/problems/flipping-an-image/

func flipAndInvertImage(image [][]int) [][]int {
	n := len(image)
	for i := 0; i < n; i++ {
		l, r := 0, n-1
		for l <= r {
			image[i][l], image[i][r] = 1-image[i][r], 1-image[i][l]
			l++
			r--
		}
	}
	return image
}
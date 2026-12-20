//go:build ignore

package main

import "fmt"

func extremumRatioSum(nums []int) float64 {
	var res float64
	for i := range len(nums) {
		mi := nums[i]
		mx := mi
		res += 1.0

		for j := i + 1; j < len(nums); j++ {
			mi = min(mi, nums[j])
			mx = max(mx, nums[j])
			res += float64(mx) / float64(mi)
		}
	}
	return res
}

func main() {
	nums := []int{1, 3, 2}
	fmt.Println(extremumRatioSum(nums))
}

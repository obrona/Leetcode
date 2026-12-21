//go:build ignore

package main

import "fmt"

// once mn < mx, mn // mx = 0
// for each end index j, find the consectutive equal same elem length

func extremumRatioSum(nums []int) int64 {
	arr := make([]int, len(nums))

	for i := range len(nums) {
		if i == 0 {
			arr[i] = 1
		} else if nums[i] == nums[i-1] {
			arr[i] = 1 + arr[i-1]
		} else {
			arr[i] = 1
		}
	}

	res := int64(0)
	for i := range len(nums) {
		res += int64(arr[i])
	}

	return res
}

func main() {
	nums := []int{2, 2, 5}
	ans := extremumRatioSum(nums)
	fmt.Println(ans)
}

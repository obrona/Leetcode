//go:build ignore

package main

import (
	"fmt"
	"slices"
)

func simulateArray(nums []int, k int) []int {
	for range k {
		next := slices.Clone(nums)

		for j := 1; j < len(nums); j++ {
			if nums[j] > nums[j-1] {
				next[j]++
			}
		}

		for j := len(nums) - 2; j > -1; j-- {
			if nums[j] <= nums[j+1] {
				next[j]--
			}
		}

		nums = next
	}
	return nums
}

func main() {
	nums := []int{3, 1, 2, 4, 2}
	k := 1

	ans := simulateArray(nums, k)
	fmt.Println(ans)
}

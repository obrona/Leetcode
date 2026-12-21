//go:build ignore

package main

import (
	"fmt"
	"slices"
)

func countGoodArrays(nums []int) int {
	mx := slices.Max(nums)
	store := make([]int, len(nums)*(mx+1))

	toPos := func(i int, end int) int {
		return i*(mx+1) + end
	}

	// handle idx = 0 seperately
	for end := 1; end <= nums[0]; end++ {
		store[toPos(0, end)] = 1
	}

	for i := 1; i < len(nums); i++ {
		for end := nums[i] + 1; end <= mx; end++ {
			store[toPos(i, end)] = 0
		}

		for end := 1; end <= nums[i]; end++ {
			a := 0

			for diff := -1; diff <= 1; diff++ {
				if 1 <= end+diff && end+diff <= mx {
					a += store[toPos(i-1, end+diff)]
					a %= int(1e9 + 7)
				}
			}

			store[toPos(i, end)] = a
		}
	}

	res := 0
	for end := 1; end <= nums[len(nums)-1]; end++ {
		res += store[toPos(len(nums)-1, end)]
		res %= int(1e9 + 7)
	}

	return res
}

func main() {
	nums := []int{1, 100, 3}
	ans := countGoodArrays(nums)
	fmt.Println(ans)
}

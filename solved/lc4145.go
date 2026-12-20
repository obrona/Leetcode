//go:build ignore

package main

import "fmt"

// for each value count the number of times it occurs, eg 5.
// then that value contributes 5 - 1 = 4 subarrays.

func countSubarrays(nums []int) int {
	store := make(map[int][]int)

	for i, v := range nums {
		if _, ok := store[v]; !ok {
			store[v] = make([]int, 0)
		}
		store[v] = append(store[v], i)
	}

	res := 0
	for _, v := range store {
		res += len(v) - 1
	}

	return res
}

func main() {
	nums := []int{1, 2, 1, 2, 1}
	fmt.Println(countSubarrays(nums))
}

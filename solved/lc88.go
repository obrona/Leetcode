//go:build ignore

package main

import (
	"fmt"
	"slices"
)

func merge(nums1 []int, m int, nums2 []int, n int) {
	orig := slices.Clone(nums1)

	ptr1, ptr2 := 0, 0
	for ptr1 < m && ptr2 < n {
		o := &nums1[ptr1+ptr2]
		if orig[ptr1] < nums2[ptr2] {
			*o = orig[ptr1]
			ptr1++
		} else {
			*o = nums2[ptr2]
			ptr2++
		}
	}

	copy(nums1[ptr1+ptr2:], orig[ptr1:])
	copy(nums1[ptr1+ptr2:], nums2[ptr2:])
}

func main() {
	nums1 := []int{1, 2, 3, 0, 0, 0}
	m := 3
	nums2 := []int{2, 5, 6}
	n := 3

	merge(nums1, m, nums2, n)
	fmt.Println(nums1)
}

//go:build ignore

// it just DSU.
// elems with the same value at the start must have the same element at the end.
// let nodes be 0, 1, 2, 3 ... n - 1
// connect nodes with same value at need to be same due to palindrome requirement.
// for each connected component, # of steps = # of distinct elems - 1.

package main

import "fmt"

type UnionFind struct {
	ps []int
	ws []int
}

func NewUnionFind(n int) *UnionFind {
	out := &UnionFind{
		ps: make([]int, n),
		ws: make([]int, n),
	}

	for i := range n {
		out.ps[i] = i
		out.ws[i] = 1
	}

	return out
}

func (uf *UnionFind) find(v int) int {
	if uf.ps[v] == v {
		return v
	} else {
		return uf.find(uf.ps[v])
	}
}

func (uf *UnionFind) join(u int, v int) {
	pu, pv := uf.find(u), uf.find(v)
	wu, wv := uf.ws[pu], uf.ws[pv]
	if wu < wv {
		uf.join(pv, pu)
		return
	}

	uf.ps[pv] = pu
	uf.ws[pu] += wv
}

func minOperations(nums []int) int {
	uf := NewUnionFind(len(nums))
	store := map[int][]int{}

	for i, x := range nums {
		arr, ok := store[x]
		if !ok {
			arr = []int{i}
		} else {
			arr = append(arr, i)
		}
		store[x] = arr
	}

	for _, arr := range store {
		root := uf.find(arr[0])
		for _, idx := range arr[1:] {
			uf.join(root, idx)
		}
	}

	for i := range len(nums) / 2 {
		uf.join(i, len(nums)-i-1)
	}

	set := map[int]map[int]struct{}{}
	for i := range len(nums) {
		root := uf.find(i)
		if _, ok := set[root]; !ok {
			set[root] = map[int]struct{}{}
		}

		v := nums[i]
		set[root][v] = struct{}{}
	}

	sum := 0
	for _, v := range set {
		sum += len(v) - 1
	}

	return sum
}

func main() {
	nums := []int{5, 38, 26, 6, 26, 6, 41, 40}
	ans := minOperations(nums)
	fmt.Println(ans)
}

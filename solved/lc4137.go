//go:build ignore

// just dijkstra.
// since len(arr) <= 8 at most 8! permutations

package main

import (
	"container/heap"
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func Key(arr []int) string {
	var sb strings.Builder
	for _, x := range arr {
		sb.WriteString(strconv.Itoa(x))
	}
	return sb.String()
}

type Item struct {
	node []int
	key  string
	dist int
}

type ItemHeap []Item

func (h ItemHeap) Len() int {
	return len(h)
}

func (h ItemHeap) Less(i, j int) bool {
	return h[i].dist < h[j].dist
}

func (h ItemHeap) Swap(i, j int) {
	h[i], h[j] = h[j], h[i]
}

func (h *ItemHeap) Push(x any) {
	*h = append(*h, x.(Item))
}

func (h *ItemHeap) Pop() any {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

func sortArray(nums []int, pre []int, cost []int) int {
	h := &ItemHeap{}
	distStore := map[string]int{}

	heap.Push(h, Item{nums, Key(nums), 0})

	for h.Len() > 0 {
		top := heap.Pop(h).(Item)
		node, key, dist := top.node, top.key, top.dist
		if v, ok := distStore[key]; ok && v < dist {
			continue
		}
		distStore[key] = dist

		if slices.IsSorted(node) {
			return dist
		}

		for i, l := range pre {
			next := slices.Clone(node)
			slices.Reverse(next[:l])

			key := Key(next)
			if v, ok := distStore[key]; !ok || v > dist+cost[i] {
				distStore[key] = dist + cost[i]
				heap.Push(h, Item{next, key, dist + cost[i]})
			}
		}
	}

	return -1
}

func main() {
	nums := []int{3, 2, 0, 1}
	pre := []int{2, 3, 4}
	cost := []int{2, 3, 7}

	ans := sortArray(nums, pre, cost)
	fmt.Println(ans)
}

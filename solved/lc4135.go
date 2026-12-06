//go:build ignore

// simple bfs.
// since we do not know the boundary cell we start bfs from the target node.

package main

import (
	"container/list"
	"fmt"
)

func minStepsToTarget(grid [][]int, target []int) int {
	dirs := map[int][]int{
		0: {-1, 0},
		1: {0, 1},
		2: {1, 0},
		3: {0, -1},
	}

	R := len(grid)
	C := len(grid[0])
	states := make([][]int, R)
	for i := range R {
		states[i] = make([]int, C)
	}

	inBounds := func(r int, c int) bool {
		return r >= 0 && r < R && c >= 0 && c < C
	}

	wave := 0
	q := list.New()
	q.PushBack(target)

	for q.Len() > 0 {
		for range q.Len() {
			v := q.Remove(q.Front()).([]int)
			r, c := v[0], v[1]

			states[r][c] = 2

			bm := grid[r][c]
			for i := range 4 {
				if (bm>>i)&1 == 1 {
					dir := dirs[i]
					nr, nc := r+dir[0], c+dir[1]

					if !inBounds(nr, nc) {
						return wave + 1
					}

					if states[nr][nc] == 0 {
						q.PushBack([]int{nr, nc})
						states[nr][nc] = 1
					}
				}
			}
		}
		wave++
	}

	return -1

}

func main() {
	grid := [][]int{{3, 12, 0}, {0, 3, 8}}
	target := []int{1, 2}

	ans := minStepsToTarget(grid, target)
	fmt.Println(ans)
}

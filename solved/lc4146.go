//go:build ignore

package main

import "fmt"

// just dp
// dp(idx, cur state, length of consecutive same state taken)
// at idx i, length of consectutive same state token can be from 1 to i + 1

func maxScore(events [][]int, transitionCost [][]int, decay []int) int64 {
	N := len(events)
	store := make([]int64, N*3*(N+1))

	toPos := func(idx int, state int, prev int) int {
		return idx*3*(N+1) + state*(N+1) + prev
	}

	for j := 0; j < 3; j++ {
		for prev := 1; prev <= N; prev++ {
			pos := toPos(N-1, j, prev)
			store[pos] = int64(events[N-1][j])
		}
	}

	for i := N - 2; i >= 0; i-- {
		for j := range 3 {
			for prev := 1; prev <= i+1; prev++ {
				pos := toPos(i, j, prev)

				change := int64(-1e17)
				for next := range 3 {
					if next == j {
						continue
					}
					change = max(change, int64(events[i][j])-int64(transitionCost[j][next])+int64(store[toPos(i+1, next, 1)]))
				}

				same := int64(events[i][j]) - int64(decay[j])*int64(prev) + store[toPos(i+1, j, prev+1)]

				ans := max(change, same)
				store[pos] = ans
			}
		}
	}

	return max(store[toPos(0, 0, 1)], store[toPos(0, 1, 1)], store[toPos(0, 2, 1)])
}

func main() {
	events := [][]int{{-1, -4, -4}, {-1, -4, -4}}
	transitionCost := [][]int{{0, 5, 5}, {5, 0, 5}, {5, 5, 0}}
	decay := []int{3, 3, 3}

	ans := maxScore(events, transitionCost, decay)
	fmt.Println(ans)
}

//go:build ignore

package main

import "fmt"

// just brute force, check every possible starting position in s.

func matchReplacement(s string, sub string, mappings [][]byte) bool {
	store := make([][]int, len(s))
	for i := range len(s) {
		store[i] = make([]int, len(sub))
	}

	canSwitch := make(map[byte]map[byte]struct{})
	for _, pair := range mappings {
		src, dest := pair[0], pair[1]

		if _, ok := canSwitch[src]; !ok {
			canSwitch[src] = make(map[byte]struct{})
		}
		canSwitch[src][dest] = struct{}{}
	}

	for i := range len(s) {
		for j := range len(sub) {
			if i+j >= len(s) {
				break
			}

			sc := s[i+j]
			subc := sub[j]

			if sc == subc {
				if j == len(sub)-1 {
					return true
				}
				continue
			}

			if _, ok := canSwitch[subc]; ok {
				if _, ok := canSwitch[subc][sc]; ok {
					if j == len(sub)-1 {
						return true
					}
					continue
				}
			}

			break
		}
	}

	return false
}

func main() {
	s := "fool3e7bar"
	sub := "leet"
	mappings := [][]byte{{'e', '3'}, {'t', '7'}, {'t', '8'}}

	ans := matchReplacement(s, sub, mappings)
	fmt.Println(ans)
}

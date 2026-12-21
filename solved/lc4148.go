//go:build ignore

package main

import "fmt"

func calculateScore(word string, chars string, limits []int) int {
	a := make(map[rune]int)
	for i, c := range chars {
		a[c] = limits[i]
	}

	b := make(map[rune]int)
	for _, c := range word {
		b[c]++
	}

	res := 0
	for c, freq := range b {
		res += min(freq, a[c])
	}

	return res
}

func main() {
	word := "aabbc"
	chars := "abc"
	limits := []int{2, 1, 3}

	ans := calculateScore(word, chars, limits)
	fmt.Println(ans)
}

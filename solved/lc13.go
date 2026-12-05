//go:build ignore

package main

import "fmt"

func romanToInt(s string) int {
	store := map[byte]int{
		'I': 1,
		'V': 5,
		'X': 10,
		'L': 50,
		'C': 100,
		'D': 500,
		'M': 1000,
	}

	res := 0
	ptr := 0
	for ptr < len(s) {
		c := s[ptr]
		if c == 'I' {
			if ptr+1 < len(s) && (s[ptr+1] == 'V' || s[ptr+1] == 'X') {
				res -= 1
			} else {
				res += 1
			}
		} else if c == 'X' {
			if ptr+1 < len(s) && (s[ptr+1] == 'L' || s[ptr+1] == 'C') {
				res -= 10
			} else {
				res += 10
			}
		} else if c == 'C' {
			if ptr+1 < len(s) && (s[ptr+1] == 'D' || s[ptr+1] == 'M') {
				res -= 100
			} else {
				res += 100
			}
		} else {
			res += store[c]
		}
		ptr += 1
	}

	return res
}

func main() {
	s := "MCMXCIV"
	ans := romanToInt(s)
	fmt.Println(ans)
}

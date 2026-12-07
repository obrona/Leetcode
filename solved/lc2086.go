//go:build ignore

// simply greedy I guess.

package main

import "fmt"

func minimumBuckets(hamsters string) int {
	cnt := 0
	for i := 0; i < len(hamsters); {
		c := hamsters[i]
		if c != 'H' {
			i++
			continue
		}

		if i+1 < len(hamsters) && hamsters[i+1] == '.' {
			cnt++
			i = i + 3
		} else if i > 0 && hamsters[i-1] == '.' {
			cnt++
			i = i + 1
		} else {
			return -1
		}
	}

	return cnt
}

func main() {
	hamsters := ".HHH."
	ans := minimumBuckets(hamsters)
	fmt.Println(ans)
}

//go:build ignore

package main

import (
	"fmt"
	"strconv"
	"strings"
)

func decryptMessage(s string) string {
	msgs := strings.Fields(s)
	out := []string{}

	for _, msg := range msgs {
		arr := strings.Split(msg, "#")
		word := arr[0]
		shift, _ := strconv.Atoi(arr[1])
		shift %= 26

		var sb strings.Builder
		for _, c := range word {
			d := 'a' + (c-'a'-rune(shift)+26)%26
			sb.WriteRune(d)
		}
		out = append(out, sb.String())
	}

	return strings.Join(out, " ")
}

func main() {
	s := "abc#1"
	fmt.Println(decryptMessage(s))
}

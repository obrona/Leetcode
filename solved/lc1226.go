//go:build ignore

package main

import (
	"fmt"
	"sync"
)

var dirs = [][]int{{1, 0}, {2, 1}, {3, 2}, {4, 3}, {4, 0}}
var forks = func() []chan int {
	var out []chan int = make([]chan int, 5)
	for i := range 5 {
		out[i] = make(chan int, 1)
	}
	return out
}()

type DiningPhilosophers struct {
}

func (this *DiningPhilosophers) wantsToEat(
	philosopher int,
	pickLeftFork func(),
	pickRightFork func(),
	eat func(),
	putLeftFork func(),
	putRightFork func(),
) {
	// TODO: implement your solution here
	pick := func(f int) {
		if f == (philosopher+1)%5 {
			pickLeftFork()
		} else {
			pickRightFork()
		}
	}
	dir := dirs[philosopher]
	x, y := dir[0], dir[1]

	forks[x] <- 1
	forks[y] <- 1
	pick(x)
	pick(y)
	eat()
	putLeftFork()
	putRightFork()
	<-forks[y]
	<-forks[x]
}

func main() {
	const n = 3 // times each philosopher eats

	var mu sync.Mutex
	var log [][3]int
	holder := [5]int{-1, -1, -1, -1, -1} // who holds each fork
	ok := true

	// left fork of p is (p+1)%5, right fork is p
	record := func(p, fork, op int) {
		mu.Lock()
		defer mu.Unlock()
		log = append(log, [3]int{p, fork, op})
		f := p
		if fork == 1 {
			f = (p + 1) % 5
		}
		switch op {
		case 1: // pick
			if holder[f] != -1 {
				fmt.Printf("ERROR: philosopher %d picked fork %d held by %d\n", p, f, holder[f])
				ok = false
			}
			holder[f] = p
		case 2: // put
			if holder[f] != p {
				fmt.Printf("ERROR: philosopher %d put fork %d it doesn't hold\n", p, f)
				ok = false
			}
			holder[f] = -1
		}
	}

	dp := &DiningPhilosophers{}
	var wg sync.WaitGroup
	for p := range 5 {
		for range n {
			wg.Add(1)
			go func() {
				defer wg.Done()
				dp.wantsToEat(p,
					func() { record(p, 1, 1) }, // pickLeftFork
					func() { record(p, 2, 1) }, // pickRightFork
					func() { record(p, 0, 3) }, // eat
					func() { record(p, 1, 2) }, // putLeftFork
					func() { record(p, 2, 2) }, // putRightFork
				)
			}()
		}
	}
	wg.Wait()

	fmt.Println(log)
	fmt.Printf("%d actions, valid=%v\n", len(log), ok)
}

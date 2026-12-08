//go:build ignore

// make oxygen the coordinator.

package main

import (
	"fmt"
	"sync"
)

type Barrier struct {
	mu  sync.Mutex
	n   int
	cnt int
	ch  chan struct{}
}

func NewBarrier(n int) *Barrier {
	b := &Barrier{
		mu:  sync.Mutex{},
		n:   n,
		cnt: 0,
		ch:  make(chan struct{}),
	}
	return b
}

func (b *Barrier) arrive_and_wait() {
	b.mu.Lock()
	b.cnt++
	ch := b.ch
	if b.cnt == b.n {
		b.cnt = 0
		b.ch = make(chan struct{})
		close(ch)
	}
	b.mu.Unlock()
	<-ch
}

type H2O struct {
	hInChan chan int
	oInChan chan int
	b       Barrier
}

func NewH2O() *H2O {
	h := &H2O{
		hInChan: make(chan int, 2),
		oInChan: make(chan int, 1),
		b:       Barrier{sync.Mutex{}, 3, 0, make(chan struct{})},
	}
	return h
}

func (h *H2O) Hydrogen(releaseHydrogen func()) {
	// releaseHydrogen() outputs "H". Do not change or remove this line.
	h.hInChan <- 1
	h.b.arrive_and_wait()

	releaseHydrogen()

	<-h.hInChan
}

func (h *H2O) Oxygen(releaseOxygen func()) {
	// releaseOxygen() outputs "H". Do not change or remove this line.
	h.oInChan <- 1
	h.b.arrive_and_wait()

	releaseOxygen()

	<-h.oInChan
}

func main() {
	h := NewH2O()
	var wg sync.WaitGroup
	wg.Add(6)

	for range 4 {
		go func() {
			defer wg.Done()
			h.Hydrogen(func() {
				fmt.Println("H")
			})
		}()
	}

	for range 2 {
		go func() {
			defer wg.Done()
			h.Oxygen(func() {
				fmt.Println("O")
			})
		}()
	}

	wg.Wait()
}

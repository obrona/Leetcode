//go:build ignore

// make oxygen the coordinator.

package main

import (
	"fmt"
	"sync"
)

type H2O struct {
	hInChan  chan int
	hOutChan chan int
	oInChan  chan int
	oOutChan chan int
}

func NewH2O() *H2O {
	h := &H2O{
		hInChan:  make(chan int, 2),
		hOutChan: make(chan int, 2),
		oInChan:  make(chan int, 1),
		oOutChan: make(chan int, 2),
	}
	return h
}

func (h *H2O) Hydrogen(releaseHydrogen func()) {
	// releaseHydrogen() outputs "H". Do not change or remove this line.
	h.hInChan <- 1

	h.oOutChan <- 1

	<-h.hOutChan

	releaseHydrogen()

	<-h.hInChan
}

func (h *H2O) Oxygen(releaseOxygen func()) {
	// releaseOxygen() outputs "H". Do not change or remove this line.
	h.oInChan <- 1

	for range 2 {
		h.hOutChan <- 1
	}

	for range 2 {
		<-h.oOutChan
	}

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

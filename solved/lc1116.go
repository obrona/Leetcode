//go:build ignore

package main

import (
	"fmt"
	"sync"
)

type ZeroEvenOdd struct {
	n      int
	side   int
	curr   int
	zeroch chan struct{}
	evench chan struct{}
	oddch  chan struct{}
}

func NewZeroEvenOdd(n int) *ZeroEvenOdd {
	zeo := &ZeroEvenOdd{
		n:    n,
		side: 0,
		curr: 1,

		zeroch: make(chan struct{}, 1),
		evench: make(chan struct{}, 1),
		oddch:  make(chan struct{}, 1),
	}
	zeo.zeroch <- struct{}{}
	return zeo
}

func (z *ZeroEvenOdd) Zero(printNumber func(int)) {
	for range z.n {
		<-z.zeroch
		printNumber(0)
		if z.curr%2 == 1 {
			z.oddch <- struct{}{}
		} else {
			z.evench <- struct{}{}
		}
	}

}

func (z *ZeroEvenOdd) Even(printNumber func(int)) {
	for range z.n / 2 {
		<-z.evench
		printNumber(z.curr)
		z.curr++
		z.zeroch <- struct{}{}
	}

}

func (z *ZeroEvenOdd) Odd(printNumber func(int)) {
	for range (z.n + 1) / 2 {
		<-z.oddch
		printNumber(z.curr)
		z.curr++
		z.zeroch <- struct{}{}
	}

}

func print(n int) {
	fmt.Println(n)
}

func main() {
	n := 20
	z := NewZeroEvenOdd(n)

	var wg sync.WaitGroup
	wg.Add(3)

	fs := []func(func(int)){z.Zero, z.Even, z.Odd}

	for i := range 3 {
		go func() {
			defer wg.Done()
			fs[i](print)
		}()
	}

	wg.Wait()
}

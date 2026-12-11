package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"

	"lr2/ds"
)

func readNumber(sc *bufio.Scanner, lo, hi int64) (int64, bool) {
	if !sc.Scan() {
		return 0, false
	}
	tok := sc.Text()
	if len(tok) > 12 {
		return 0, false
	}
	for _, c := range tok {
		if c < '0' || c > '9' {
			return 0, false
		}
	}
	v, err := strconv.ParseInt(tok, 10, 64)
	return v, err == nil && v >= lo && v <= hi
}

func main() {
	sc := bufio.NewScanner(os.Stdin)
	sc.Buffer(make([]byte, 1024*1024), 1024*1024)
	sc.Split(bufio.ScanWords)

	n, ok := readNumber(sc, 1, 100000)
	if !ok {
		fmt.Fprintln(os.Stderr, "Ошибка: N должно быть целым числом от 1 до 100000")
		os.Exit(1)
	}
	blocks := ds.NewArray()
	for i := int64(0); i < n; i++ {
		w, ok1 := readNumber(sc, 1, 1_000_000_000)
		h, ok2 := readNumber(sc, 1, 1_000_000_000)
		if !ok1 || !ok2 {
			fmt.Fprintf(os.Stderr, "Ошибка: блок %d — ожидаются два натуральных числа до 10^9\n", i+1)
			os.Exit(1)
		}
		blocks.PushBack(fmt.Sprintf("%d %d", w, h))
	}

	best := ds.NewChainHashTable[int64, int64](16)
	widths := make([]int64, 0, blocks.Size())
	for i := 0; i < blocks.Size(); i++ {
		b, _ := blocks.Get(i)
		parts := strings.Fields(b)
		w, _ := strconv.ParseInt(parts[0], 10, 64)
		h, _ := strconv.ParseInt(parts[1], 10, 64)
		if cur, ok := best.Get(w); !ok {
			best.Put(w, h)
			widths = append(widths, w)
		} else if h > cur {
			best.Put(w, h)
		}
	}
	var total int64
	for _, w := range widths {
		h, _ := best.Get(w)
		total += h
	}
	fmt.Println(total)
}

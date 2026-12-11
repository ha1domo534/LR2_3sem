package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"

	"lr2/ds"
)

func main() {
	sc := bufio.NewScanner(os.Stdin)
	sc.Buffer(make([]byte, 1<<20), 1<<20)
	sc.Split(bufio.ScanWords)
	var tokens []string
	for sc.Scan() {
		t := strings.TrimRight(sc.Text(), ",.")
		if t == "" || t == "=" || t == "cap" || t == "Q" || t == "Queries" {
			continue
		}
		tokens = append(tokens, t)
	}
	if len(tokens) < 2 {
		fmt.Fprintln(os.Stderr, "Ошибка: ожидаются ёмкость и число запросов")
		os.Exit(1)
	}
	capacity, err1 := strconv.Atoi(tokens[0])
	q, err2 := strconv.Atoi(tokens[1])
	if err1 != nil || err2 != nil || capacity < 0 || q < 0 || capacity > 1_000_000 || q > 1_000_000 {
		fmt.Fprintln(os.Stderr, "Ошибка: ожидаются ёмкость и число запросов")
		os.Exit(1)
	}

	cache := ds.NewLFUCache(capacity)
	var results []string
	pos := 2
	for i := 0; i < q; i++ {
		if pos >= len(tokens) {
			fmt.Fprintf(os.Stderr, "Ошибка: запросов меньше, чем Q = %d\n", q)
			os.Exit(1)
		}
		switch tokens[pos] {
		case "SET":
			if pos+2 < len(tokens) {
				x, e1 := strconv.ParseInt(tokens[pos+1], 10, 64)
				y, e2 := strconv.ParseInt(tokens[pos+2], 10, 64)
				if e1 == nil && e2 == nil {
					cache.Set(x, y)
					pos += 3
					continue
				}
			}
		case "GET":
			if pos+1 < len(tokens) {
				if x, err := strconv.ParseInt(tokens[pos+1], 10, 64); err == nil {
					results = append(results, strconv.FormatInt(cache.Get(x), 10))
					pos += 2
					continue
				}
			}
		}
		fmt.Fprintf(os.Stderr, "Ошибка в запросе №%d («%s»)\n", i+1, tokens[pos])
		os.Exit(1)
	}
	fmt.Println(strings.Join(results, " "))
}

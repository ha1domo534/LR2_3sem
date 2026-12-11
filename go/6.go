package main

import (
	"bufio"
	"fmt"
	"math/rand"
	"os"
	"strconv"
	"time"

	"lr2/ds"
)

type table[K comparable, V any] interface {
	Put(K, V) bool
	Get(K) (V, bool)
	Contains(K) bool
	LoadFactor() float64
	Stats() ds.HashStats
}

func longest(s string, t table[byte, int]) (length, start int) {
	left := 0
	for i := 0; i < len(s); i++ {
		if prev, ok := t.Get(s[i]); ok && prev >= left {
			left = prev + 1
		}
		t.Put(s[i], i)
		if i-left+1 > length {
			length, start = i-left+1, left
		}
	}
	return length, start
}

func printSubstring(s string) {
	l1, start := longest(s, ds.NewChainHashTable[byte, int](16))
	l2, _ := longest(s, ds.NewCuckooHashTable[byte, int](16))
	if l1 != l2 {
		fmt.Fprintln(os.Stderr, "Внутренняя ошибка: таблицы дали разный результат")
	}
	fmt.Printf("Ввод: \"%s\"\nВывод: %d", s, l1)
	if l1 > 0 {
		fmt.Printf(" (%s)", s[start:start+l1])
	}
	fmt.Println()
}

func makeKeys(n int, seed int64) []string {
	r := rand.New(rand.NewSource(seed))
	keys := make([]string, n)
	for i := range keys {
		keys[i] = "key_" + strconv.FormatUint(r.Uint64(), 10)
	}
	return keys
}

func measure(name string, n int, t table[string, int], keys, missing []string, longestChain func() string) {
	t0 := time.Now()
	for i, k := range keys {
		t.Put(k, i)
	}
	t1 := time.Now()
	before := t.Stats().Probes
	found := 0
	for _, k := range keys {
		if t.Contains(k) {
			found++
		}
	}
	t2 := time.Now()
	hitProbes := t.Stats().Probes - before
	for _, k := range missing {
		if t.Contains(k) {
			found++
		}
	}
	t3 := time.Now()
	if found != len(keys) {
		fmt.Fprintln(os.Stderr, "Ошибка: найдено", found, "ключей")
	}
	ms := func(a, b time.Time) float64 { return float64(b.Sub(a).Microseconds()) / 1000 }
	st := t.Stats()
	fmt.Printf("%-9d%s   %12.2f %12.2f %12.2f %10.2f %9d %9d %8.2f %9s\n", n, name, ms(t0, t1), ms(t1, t2),
		ms(t2, t3), float64(hitProbes)/float64(len(keys)), st.Rehashes, st.Evictions, t.LoadFactor(), longestChain())
}

func analysis(sizes []int) {
	fmt.Println("Эмпирический анализ: метод цепочек и хеширование кукушки")
	fmt.Println("N        Метод       Вставка,мс    Поиск+,мс    Поиск-,мс Проб/поиск  Перестр.   Вытесн. Загрузка Макс.цеп.")
	for _, n := range sizes {
		keys, missing := makeKeys(n, 2026), makeKeys(n, 7)
		chain := ds.NewChainHashTable[string, int](16)
		measure("цепочки", n, chain, keys, missing, func() string { return strconv.Itoa(chain.LongestChain()) })
		cuckoo := ds.NewCuckooHashTable[string, int](16)
		measure("кукушка", n, cuckoo, keys, missing, func() string { return "—" })
	}
	fmt.Println("Поиск+ — поиск существующих ключей, Поиск- — отсутствующих.")
}

func main() {
	args := os.Args[1:]
	switch {
	case len(args) == 0:
		analysis([]int{1000, 10000, 100000})
		fmt.Println()
		printSubstring("abcabcbb")
		printSubstring("bbbbb")
	case args[0] == "analysis":
		sizes := []int{}
		for _, a := range args[1:] {
			n, err := strconv.Atoi(a)
			if err != nil || n <= 0 || n > 5_000_000 {
				fmt.Fprintln(os.Stderr, "N должно быть от 1 до 5000000")
				os.Exit(1)
			}
			sizes = append(sizes, n)
		}
		if len(sizes) == 0 {
			sizes = []int{1000, 10000, 100000}
		}
		analysis(sizes)
	case args[0] == "substring":
		s := ""
		if len(args) > 1 {
			s = args[1]
		} else {
			sc := bufio.NewScanner(os.Stdin)
			sc.Buffer(make([]byte, 1<<20), 1<<20)
			if sc.Scan() {
				s = sc.Text()
			}
		}
		if len(s) > 50000 {
			fmt.Fprintln(os.Stderr, "Длина строки не должна превышать 50000 символов")
			os.Exit(1)
		}
		printSubstring(s)
	default:
		fmt.Fprintln(os.Stderr, "Использование: task6_hash analysis [N...] | substring <строка>")
		os.Exit(1)
	}
}

package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
	"sort"
	"strings"

	"lr2/ds"
)

func load(path string) map[string]*ds.HashSet {
	sets := map[string]*ds.HashSet{}
	f, err := os.Open(path)
	if err != nil {
		return sets
	}
	defer func() { _ = f.Close() }()
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		fields := strings.Fields(sc.Text())
		if len(fields) < 2 || fields[0] != "SET" {
			continue
		}
		s := ds.NewHashSet(16)
		for _, x := range fields[2:] {
			s.Add(x)
		}
		sets[fields[1]] = s
	}
	return sets
}

func save(path string, sets map[string]*ds.HashSet) error {
	names := make([]string, 0, len(sets))
	for n := range sets {
		names = append(names, n)
	}
	sort.Strings(names)
	var b strings.Builder
	for _, n := range names {
		b.WriteString("SET " + n)
		for _, x := range sets[n].All() {
			b.WriteString(" " + x)
		}
		b.WriteString("\n")
	}
	return os.WriteFile(path, []byte(b.String()), 0o600)
}

func main() {
	file := flag.String("file", "", "файл с множествами")
	query := flag.String("query", "", "запрос: SETADD|SETDEL|SET_AT [имя] элемент")
	flag.Parse()
	tokens := strings.Fields(*query)
	if *file == "" || len(tokens) < 2 || len(tokens) > 3 {
		fmt.Fprintln(os.Stderr, "Использование: task2_set --file <файл> --query '<SETADD|SETDEL|SET_AT> [имя] <элемент>'")
		os.Exit(1)
	}
	cmd, item, name := tokens[0], tokens[len(tokens)-1], "set"
	if len(tokens) == 3 {
		name = tokens[1]
	}
	sets := load(*file)

	switch cmd {
	case "SET_AT":
		s, ok := sets[name]
		if ok && s.Contains(item) {
			fmt.Println("TRUE")
		} else {
			fmt.Println("FALSE")
		}
		return
	case "SETADD":
		s, ok := sets[name]
		if !ok {
			s = ds.NewHashSet(16)
			sets[name] = s
		}
		if s.Add(item) {
			fmt.Printf("-> добавлен %s в множество %s\n", item, name)
		} else {
			fmt.Printf("-> элемент %s уже есть в множестве %s\n", item, name)
		}
	case "SETDEL":
		s, ok := sets[name]
		if !ok || !s.Remove(item) {
			fmt.Printf("-> элемента %s нет в множестве %s\n", item, name)
			return
		}
		fmt.Printf("-> удалён %s из множества %s\n", item, name)
	default:
		fmt.Fprintln(os.Stderr, "Неизвестная команда:", cmd)
		os.Exit(1)
	}
	if err := save(*file, sets); err != nil {
		fmt.Fprintln(os.Stderr, "Не удалось записать файл:", err)
		os.Exit(1)
	}
}

package main

import (
	"bufio"
	"errors"
	"fmt"
	"os"
	"strings"

	"lr2/ds"
)

type subset struct {
	items []string
	set   *ds.HashSet
}

func parse(text string) ([]subset, error) {
	var subsets []subset
	depth := 0
	number := ""
	flush := func() {
		if number == "" {
			return
		}
		s := &subsets[len(subsets)-1]
		if s.set.Add(number) {
			s.items = append(s.items, number)
		}
		number = ""
	}
	for _, c := range text {
		switch {
		case c == '{':
			depth++
			if depth == 2 {
				subsets = append(subsets, subset{set: ds.NewHashSet(16)})
			}
			if depth > 2 {
				return nil, errors.New("слишком глубокая вложенность скобок")
			}
		case c == '}':
			if depth == 2 {
				flush()
			}
			depth--
			if depth < 0 {
				return nil, errors.New("лишняя закрывающая скобка")
			}
		case c >= '0' && c <= '9':
			if depth != 2 {
				return nil, errors.New("число вне подмножества")
			}
			number += string(c)
		case c == ',' || c == ' ' || c == '\t' || c == '\n' || c == '\r':
			if depth == 2 {
				flush()
			}
		default:
			return nil, fmt.Errorf("недопустимый символ '%c'", c)
		}
	}
	if depth != 0 {
		return nil, errors.New("скобки не сбалансированы")
	}
	if len(subsets) < 2 {
		return nil, errors.New("нужно хотя бы два подмножества")
	}
	return subsets, nil
}

func format(s subset) string { return "{" + strings.Join(s.items, ", ") + "}" }

func main() {
	var text string
	if len(os.Args) > 1 {
		text = strings.Join(os.Args[1:], " ")
	} else {
		sc := bufio.NewScanner(os.Stdin)
		for sc.Scan() {
			text += sc.Text() + " "
		}
	}
	subsets, err := parse(text)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Ошибка ввода:", err)
		os.Exit(1)
	}

	bestA, bestB, bestCount := 0, 1, -1
	var bestCommon []string
	for a := 0; a < len(subsets); a++ {
		for b := a + 1; b < len(subsets); b++ {
			small, large := subsets[a], subsets[b]
			if len(small.items) > len(large.items) {
				small, large = large, small
			}
			var common []string
			for _, x := range small.items {
				if large.set.Contains(x) {
					common = append(common, x)
				}
			}
			if len(common) >= bestCount {
				bestA, bestB, bestCount, bestCommon = a, b, len(common), common
			}
		}
	}
	fmt.Printf("{%s, %s}, количество общих элементов: %d", format(subsets[bestA]), format(subsets[bestB]), bestCount)
	if bestCount > 0 {
		fmt.Printf(" (элементы %s)", strings.Join(bestCommon, ", "))
	}
	fmt.Println()
}

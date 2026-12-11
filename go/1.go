package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"

	"lr2/ds"
)

func dfsTree(tree *ds.CompleteBinaryTree) []string {
	values := tree.All()
	order := []string{}
	if len(values) == 0 {
		return order
	}
	stack := ds.NewStack()
	stack.Push("0")
	for stack.Size() > 0 {
		top, _ := stack.Pop()
		i, _ := strconv.Atoi(top)
		order = append(order, values[i])
		if r := 2*i + 2; r < len(values) {
			stack.Push(strconv.Itoa(r))
		}
		if l := 2*i + 1; l < len(values) {
			stack.Push(strconv.Itoa(l))
		}
	}
	return order
}

type graph struct {
	adjacency *ds.ChainHashTable[string, *ds.SinglyList]
}

func newGraph() *graph {
	return &graph{adjacency: ds.NewChainHashTable[string, *ds.SinglyList](16)}
}

func (g *graph) neighbours(v string) *ds.SinglyList {
	if l, ok := g.adjacency.Get(v); ok {
		return l
	}
	l := ds.NewSinglyList()
	g.adjacency.Put(v, l)
	return l
}

func (g *graph) addEdge(from, to string, directed bool) {
	g.neighbours(from).PushBack(to)
	g.neighbours(to)
	if !directed {
		g.neighbours(to).PushBack(from)
	}
}

func (g *graph) dfs(start string) []string {
	order := []string{}
	visited := ds.NewHashSet(16)
	stack := ds.NewStack()
	stack.Push(start)
	for stack.Size() > 0 {
		v, _ := stack.Pop()
		if visited.Contains(v) {
			continue
		}
		visited.Add(v)
		order = append(order, v)
		next := g.neighbours(v).All()
		for i := len(next) - 1; i >= 0; i-- {
			if !visited.Contains(next[i]) {
				stack.Push(next[i])
			}
		}
	}
	return order
}

func runTree(values []string) {
	tree := ds.NewCompleteBinaryTree()
	for _, v := range values {
		tree.Insert(v)
	}
	fmt.Println("Дерево (по уровням):", strings.Join(values, " "))
	fmt.Println("DFS (прямой обход):", strings.Join(dfsTree(tree), " -> "))
}

func runGraph(start string, edges []string) error {
	g := newGraph()
	for _, e := range edges {
		pos := strings.IndexAny(e, "->")
		if pos <= 0 || pos+1 >= len(e) {
			return fmt.Errorf("неверное ребро: %s (ожидается X-Y или X>Y)", e)
		}
		g.addEdge(e[:pos], e[pos+1:], e[pos] == '>')
	}
	if !g.adjacency.Contains(start) {
		return fmt.Errorf("вершины %s нет в графе", start)
	}
	fmt.Println("Рёбра:", strings.Join(edges, " "))
	fmt.Printf("DFS из %s: %s\n", start, strings.Join(g.dfs(start), " -> "))
	return nil
}

func main() {
	args := os.Args[1:]
	var err error
	switch {
	case len(args) == 0:
		runTree([]string{"1", "2", "3", "4", "5", "6", "7"})
		fmt.Println()
		err = runGraph("A", []string{"A-B", "A-C", "B-D", "C-D", "D-E", "F-G"})
	case args[0] == "tree" && len(args) >= 2:
		runTree(args[1:])
	case args[0] == "graph" && len(args) >= 3:
		err = runGraph(args[1], args[2:])
	default:
		err = fmt.Errorf("использование: task1_dfs tree <значения> | graph <старт> <рёбра>")
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}

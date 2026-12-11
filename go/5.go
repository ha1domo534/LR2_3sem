package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"

	"lr2/ds"
)

func main() {
	sc := bufio.NewScanner(os.Stdin)
	sc.Split(bufio.ScanWords)
	tree := ds.NewBST()
	terminated := false
	for sc.Scan() {
		x, err := strconv.ParseInt(sc.Text(), 10, 64)
		if err != nil {
			fmt.Fprintf(os.Stderr, "Ошибка: «%s» не является целым числом\n", sc.Text())
			os.Exit(1)
		}
		if x == 0 {
			terminated = true
			break
		}
		tree.Insert(x)
	}
	if !terminated {
		fmt.Fprintln(os.Stderr, "Предупреждение: последовательность не завершена нулём")
	}
	fmt.Println(tree.Height())
}

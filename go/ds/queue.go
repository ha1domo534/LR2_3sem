package ds

import "fmt"

type Queue struct {
	data []string
}

func NewQueue() *Queue { return &Queue{data: make([]string, 0)} }

func (q *Queue) Push(x string) { q.data = append(q.data, x) }

func (q *Queue) Pop() (string, bool) {
	if len(q.data) == 0 {
		return "", false
	}
	v := q.data[0]
	q.data = q.data[1:]
	return v, true
}

func (q *Queue) Peek() (string, bool) {
	if len(q.data) == 0 {
		return "", false
	}
	return q.data[0], true
}

func (q *Queue) Size() int { return len(q.data) }

func (q *Queue) Print() {
	for i := 0; i < len(q.data); i++ {
		if i > 0 {
			fmt.Print(" ")
		}
		fmt.Print(q.data[i])
	}
	fmt.Println()
}

func (q *Queue) All() []string     { return q.data }
func (q *Queue) SetAll(v []string) { q.data = v }

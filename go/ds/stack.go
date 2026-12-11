package ds

import "fmt"

type Stack struct {
	data []string
}

func NewStack() *Stack { return &Stack{data: make([]string, 0)} }

func (s *Stack) Push(x string) { s.data = append(s.data, x) }

func (s *Stack) Pop() (string, bool) {
	if len(s.data) == 0 {
		return "", false
	}
	v := s.data[len(s.data)-1]
	s.data = s.data[:len(s.data)-1]
	return v, true
}

func (s *Stack) Peek() (string, bool) {
	if len(s.data) == 0 {
		return "", false
	}
	return s.data[len(s.data)-1], true
}

func (s *Stack) Size() int { return len(s.data) }

func (s *Stack) Print() {
	for i := len(s.data) - 1; i >= 0; i-- {
		fmt.Println(s.data[i])
	}
}

func (s *Stack) All() []string     { return s.data }
func (s *Stack) SetAll(v []string) { s.data = v }

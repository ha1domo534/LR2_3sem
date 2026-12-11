package ds

import "fmt"

type Array struct {
	data     []string
	size     int
	capacity int
}

func NewArray() *Array {
	return &Array{data: make([]string, 4), size: 0, capacity: 4}
}

func (a *Array) grow() {
	a.capacity *= 2
	newData := make([]string, a.capacity)
	for i := 0; i < a.size; i++ {
		newData[i] = a.data[i]
	}
	a.data = newData
}

func (a *Array) PushBack(x string) {
	if a.size == a.capacity {
		a.grow()
	}
	a.data[a.size] = x
	a.size++
}

func (a *Array) PushAt(index int, x string) bool {
	if index < 0 || index > a.size {
		return false
	}
	if a.size == a.capacity {
		a.grow()
	}
	for i := a.size; i > index; i-- {
		a.data[i] = a.data[i-1]
	}
	a.data[index] = x
	a.size++
	return true
}

func (a *Array) Get(index int) (string, bool) {
	if index < 0 || index >= a.size {
		return "", false
	}
	return a.data[index], true
}

func (a *Array) Del(index int) bool {
	if index < 0 || index >= a.size {
		return false
	}
	for i := index; i < a.size-1; i++ {
		a.data[i] = a.data[i+1]
	}
	a.size--
	a.data[a.size] = ""
	return true
}

func (a *Array) Set(index int, x string) bool {
	if index < 0 || index >= a.size {
		return false
	}
	a.data[index] = x
	return true
}

func (a *Array) Size() int { return a.size }

func (a *Array) Print() {
	for i := 0; i < a.size; i++ {
		if i > 0 {
			fmt.Print(" ")
		}
		fmt.Print(a.data[i])
	}
	fmt.Println()
}

func (a *Array) All() []string {
	res := make([]string, a.size)
	for i := 0; i < a.size; i++ {
		res[i] = a.data[i]
	}
	return res
}

func (a *Array) SetAll(v []string) {
	a.capacity = 4
	if len(v) > a.capacity {
		a.capacity = len(v) * 2
	}
	a.data = make([]string, a.capacity)
	a.size = len(v)
	copy(a.data, v)
}

package ds

import "fmt"

type SNode struct {
	val  string
	next *SNode
}

type SinglyList struct {
	head *SNode
	cnt  int
}

func NewSinglyList() *SinglyList { return &SinglyList{head: nil, cnt: 0} }

func (l *SinglyList) PushFront(x string) {
	n := &SNode{val: x, next: l.head}
	l.head = n
	l.cnt++
}

func (l *SinglyList) PushBack(x string) {
	n := &SNode{val: x}
	if l.head == nil {
		l.head = n
	} else {
		p := l.head
		for p.next != nil {
			p = p.next
		}
		p.next = n
	}
	l.cnt++
}

func (l *SinglyList) PushBefore(target, x string) bool {
	if l.head == nil {
		return false
	}
	if l.head.val == target {
		l.PushFront(x)
		return true
	}
	p := l.head
	for p.next != nil && p.next.val != target {
		p = p.next
	}
	if p.next == nil {
		return false
	}
	n := &SNode{val: x, next: p.next}
	p.next = n
	l.cnt++
	return true
}

func (l *SinglyList) PushAfter(target, x string) bool {
	p := l.head
	for p != nil && p.val != target {
		p = p.next
	}
	if p == nil {
		return false
	}
	n := &SNode{val: x, next: p.next}
	p.next = n
	l.cnt++
	return true
}

func (l *SinglyList) DelFront() (string, bool) {
	if l.head == nil {
		return "", false
	}
	old := l.head
	l.head = old.next
	l.cnt--
	return old.val, true
}

func (l *SinglyList) DelBack() (string, bool) {
	if l.head == nil {
		return "", false
	}
	if l.head.next == nil {
		v := l.head.val
		l.head = nil
		l.cnt--
		return v, true
	}
	p := l.head
	for p.next.next != nil {
		p = p.next
	}
	v := p.next.val
	p.next = nil
	l.cnt--
	return v, true
}

func (l *SinglyList) DelBefore(target string) bool {
	if l.head == nil || l.head.val == target || l.head.next == nil {
		return false
	}
	if l.head.next.val == target {
		l.DelFront()
		return true
	}
	p := l.head
	for p.next.next != nil && p.next.next.val != target {
		p = p.next
	}
	if p.next.next == nil {
		return false
	}
	p.next = p.next.next
	l.cnt--
	return true
}

func (l *SinglyList) DelAfter(target string) bool {
	p := l.head
	for p != nil && p.val != target {
		p = p.next
	}
	if p == nil || p.next == nil {
		return false
	}
	p.next = p.next.next
	l.cnt--
	return true
}

func (l *SinglyList) DelValue(x string) bool {
	if l.head == nil {
		return false
	}
	if l.head.val == x {
		l.DelFront()
		return true
	}
	p := l.head
	for p.next != nil && p.next.val != x {
		p = p.next
	}
	if p.next == nil {
		return false
	}
	p.next = p.next.next
	l.cnt--
	return true
}

func (l *SinglyList) Find(x string) bool {
	p := l.head
	for p != nil {
		if p.val == x {
			return true
		}
		p = p.next
	}
	return false
}

func (l *SinglyList) GetAt(index int) (string, bool) {
	if index < 0 {
		return "", false
	}
	p := l.head
	for i := 0; i < index && p != nil; i++ {
		p = p.next
	}
	if p == nil {
		return "", false
	}
	return p.val, true
}

func (l *SinglyList) Size() int { return l.cnt }

func (l *SinglyList) Print() {
	p := l.head
	for p != nil {
		fmt.Print(p.val, " ")
		p = p.next
	}
	fmt.Println()
}

func (l *SinglyList) All() []string {
	var res []string
	p := l.head
	for p != nil {
		res = append(res, p.val)
		p = p.next
	}
	return res
}

func (l *SinglyList) SetAll(v []string) {
	l.head = nil
	l.cnt = 0
	for _, x := range v {
		l.PushBack(x)
	}
}

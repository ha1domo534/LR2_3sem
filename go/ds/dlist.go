package ds

import "fmt"

type DNode struct {
	val        string
	prev, next *DNode
}

type DoublyList struct {
	head, tail *DNode
	cnt        int
}

func NewDoublyList() *DoublyList { return &DoublyList{head: nil, tail: nil, cnt: 0} }

func (l *DoublyList) PushFront(x string) {
	n := &DNode{val: x, next: l.head}
	if l.head != nil {
		l.head.prev = n
	}
	l.head = n
	if l.tail == nil {
		l.tail = n
	}
	l.cnt++
}

func (l *DoublyList) PushBack(x string) {
	n := &DNode{val: x, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	}
	l.tail = n
	if l.head == nil {
		l.head = n
	}
	l.cnt++
}

func (l *DoublyList) PushBefore(target, x string) bool {
	p := l.head
	for p != nil && p.val != target {
		p = p.next
	}
	if p == nil {
		return false
	}
	n := &DNode{val: x, prev: p.prev, next: p}
	if p.prev != nil {
		p.prev.next = n
	} else {
		l.head = n
	}
	p.prev = n
	l.cnt++
	return true
}

func (l *DoublyList) PushAfter(target, x string) bool {
	p := l.head
	for p != nil && p.val != target {
		p = p.next
	}
	if p == nil {
		return false
	}
	n := &DNode{val: x, prev: p, next: p.next}
	if p.next != nil {
		p.next.prev = n
	} else {
		l.tail = n
	}
	p.next = n
	l.cnt++
	return true
}

func (l *DoublyList) DelFront() (string, bool) {
	if l.head == nil {
		return "", false
	}
	v := l.head.val
	l.head = l.head.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
	l.cnt--
	return v, true
}

func (l *DoublyList) DelBack() (string, bool) {
	if l.tail == nil {
		return "", false
	}
	v := l.tail.val
	l.tail = l.tail.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
	l.cnt--
	return v, true
}

func (l *DoublyList) DelBefore(target string) bool {
	p := l.head
	for p != nil && p.val != target {
		p = p.next
	}
	if p == nil || p.prev == nil {
		return false
	}
	t := p.prev
	p.prev = t.prev
	if t.prev != nil {
		t.prev.next = p
	} else {
		l.head = p
	}
	l.cnt--
	return true
}

func (l *DoublyList) DelAfter(target string) bool {
	p := l.head
	for p != nil && p.val != target {
		p = p.next
	}
	if p == nil || p.next == nil {
		return false
	}
	t := p.next
	p.next = t.next
	if t.next != nil {
		t.next.prev = p
	} else {
		l.tail = p
	}
	l.cnt--
	return true
}

func (l *DoublyList) DelValue(x string) bool {
	p := l.head
	for p != nil && p.val != x {
		p = p.next
	}
	if p == nil {
		return false
	}
	switch p {
	case l.head:
		l.DelFront()
	case l.tail:
		l.DelBack()
	default:
		p.prev.next = p.next
		p.next.prev = p.prev
		l.cnt--
	}
	return true
}

func (l *DoublyList) Find(x string) bool {
	p := l.head
	for p != nil {
		if p.val == x {
			return true
		}
		p = p.next
	}
	return false
}

func (l *DoublyList) GetAt(index int) (string, bool) {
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

func (l *DoublyList) Size() int { return l.cnt }

func (l *DoublyList) Print() {
	p := l.head
	for p != nil {
		if p.prev != nil {
			fmt.Print(" <-> ")
		}
		fmt.Print(p.val)
		p = p.next
	}
	fmt.Println()
}

func (l *DoublyList) All() []string {
	var res []string
	p := l.head
	for p != nil {
		res = append(res, p.val)
		p = p.next
	}
	return res
}

func (l *DoublyList) SetAll(v []string) {
	l.head = nil
	l.tail = nil
	l.cnt = 0
	for _, x := range v {
		l.PushBack(x)
	}
}

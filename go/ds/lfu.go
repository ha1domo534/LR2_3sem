package ds

// LFUCache — кэш с вытеснением наименее часто используемого элемента
// (задание 7, вариант 2). Все операции за O(1): ключи хранятся в хеш-таблице
// методом цепочек, узлы каждой частоты — в двусвязном списке (в начале самые
// свежие). При равной частоте вытесняется элемент, к которому дольше всего
// не обращались.
type LFUCache struct {
	capacity int
	minFreq  int
	keys     *ChainHashTable[int64, *lfuNode]
	buckets  *ChainHashTable[int, *freqList]
}

type lfuNode struct {
	key, value int64
	freq       int
	prev, next *lfuNode
}

type freqList struct {
	head, tail *lfuNode
	size       int
}

func (l *freqList) pushFront(n *lfuNode) {
	n.prev, n.next = nil, l.head
	if l.head != nil {
		l.head.prev = n
	}
	l.head = n
	if l.tail == nil {
		l.tail = n
	}
	l.size++
}

func (l *freqList) unlink(n *lfuNode) {
	if n.prev != nil {
		n.prev.next = n.next
	} else {
		l.head = n.next
	}
	if n.next != nil {
		n.next.prev = n.prev
	} else {
		l.tail = n.prev
	}
	n.prev, n.next = nil, nil
	l.size--
}

// NewLFUCache создаёт кэш заданной ёмкости.
func NewLFUCache(capacity int) *LFUCache {
	return &LFUCache{
		capacity: max(capacity, 0),
		keys:     NewChainHashTable[int64, *lfuNode](16),
		buckets:  NewChainHashTable[int, *freqList](16),
	}
}

func (c *LFUCache) listFor(freq int) *freqList {
	if l, ok := c.buckets.Get(freq); ok {
		return l
	}
	l := &freqList{}
	c.buckets.Put(freq, l)
	return l
}

func (c *LFUCache) touch(n *lfuNode) {
	old := c.listFor(n.freq)
	old.unlink(n)
	if old.size == 0 {
		c.buckets.Remove(n.freq)
		if c.minFreq == n.freq {
			c.minFreq++
		}
	}
	n.freq++
	c.listFor(n.freq).pushFront(n)
}

// Get возвращает значение ключа или -1, если его нет.
func (c *LFUCache) Get(key int64) int64 {
	n, ok := c.keys.Get(key)
	if !ok {
		return -1
	}
	c.touch(n)
	return n.value
}

// Set записывает значение; при переполнении вытесняет элемент.
func (c *LFUCache) Set(key, value int64) {
	if c.capacity == 0 {
		return
	}
	if n, ok := c.keys.Get(key); ok {
		n.value = value
		c.touch(n)
		return
	}
	if c.keys.Size() == c.capacity {
		victims := c.listFor(c.minFreq)
		victim := victims.tail
		victims.unlink(victim)
		if victims.size == 0 {
			c.buckets.Remove(c.minFreq)
		}
		c.keys.Remove(victim.key)
	}
	n := &lfuNode{key: key, value: value, freq: 1}
	c.keys.Put(key, n)
	c.listFor(1).pushFront(n)
	c.minFreq = 1
}

// Size — число элементов в кэше.
func (c *LFUCache) Size() int { return c.keys.Size() }

package ds

import "hash/maphash"

// HashStats — счётчики для эмпирического анализа хеш-таблиц.
type HashStats struct {
	Probes    int64 // просмотрено ячеек или узлов
	Rehashes  int64 // перестроек таблицы
	Evictions int64 // вытеснений ключей (только кукушка)
}

// ---------------------- Метод цепочек ----------------------

// ChainHashTable — хеш-таблица с разрешением коллизий цепочками.
type ChainHashTable[K comparable, V any] struct {
	buckets []*chainNode[K, V]
	count   int
	seed    maphash.Seed
	stats   HashStats
}

type chainNode[K comparable, V any] struct {
	key   K
	value V
	next  *chainNode[K, V]
}

// NewChainHashTable создаёт таблицу с начальной ёмкостью capacity.
func NewChainHashTable[K comparable, V any](capacity int) *ChainHashTable[K, V] {
	if capacity <= 0 {
		capacity = 16
	}
	return &ChainHashTable[K, V]{buckets: make([]*chainNode[K, V], capacity), seed: maphash.MakeSeed()}
}

func (t *ChainHashTable[K, V]) index(key K) int {
	return int(maphash.Comparable(t.seed, key) % uint64(len(t.buckets)))
}

func (t *ChainHashTable[K, V]) find(key K) *chainNode[K, V] {
	for p := t.buckets[t.index(key)]; p != nil; p = p.next {
		t.stats.Probes++
		if p.key == key {
			return p
		}
	}
	t.stats.Probes++
	return nil
}

// Put вставляет или заменяет значение; true — если ключ новый.
func (t *ChainHashTable[K, V]) Put(key K, value V) bool {
	if n := t.find(key); n != nil {
		n.value = value
		return false
	}
	if t.count+1 > len(t.buckets)*3/4 {
		t.rehash(len(t.buckets) * 2)
	}
	i := t.index(key)
	t.buckets[i] = &chainNode[K, V]{key: key, value: value, next: t.buckets[i]}
	t.count++
	return true
}

// Get возвращает значение и признак наличия ключа.
func (t *ChainHashTable[K, V]) Get(key K) (V, bool) {
	if n := t.find(key); n != nil {
		return n.value, true
	}
	var zero V
	return zero, false
}

// Contains проверяет наличие ключа.
func (t *ChainHashTable[K, V]) Contains(key K) bool { return t.find(key) != nil }

// Remove удаляет ключ; false — если его не было.
func (t *ChainHashTable[K, V]) Remove(key K) bool {
	i := t.index(key)
	var prev *chainNode[K, V]
	for p := t.buckets[i]; p != nil; prev, p = p, p.next {
		t.stats.Probes++
		if p.key == key {
			if prev == nil {
				t.buckets[i] = p.next
			} else {
				prev.next = p.next
			}
			t.count--
			return true
		}
	}
	return false
}

func (t *ChainHashTable[K, V]) rehash(capacity int) {
	t.stats.Rehashes++
	old := t.buckets
	t.buckets = make([]*chainNode[K, V], capacity)
	for _, head := range old {
		for p := head; p != nil; {
			next := p.next
			i := t.index(p.key)
			p.next = t.buckets[i]
			t.buckets[i] = p
			p = next
		}
	}
}

// Size — число ключей.
func (t *ChainHashTable[K, V]) Size() int { return t.count }

// LoadFactor — отношение числа ключей к числу корзин.
func (t *ChainHashTable[K, V]) LoadFactor() float64 {
	return float64(t.count) / float64(len(t.buckets))
}

// Stats — счётчики операций.
func (t *ChainHashTable[K, V]) Stats() HashStats { return t.stats }

// LongestChain — длина самой длинной цепочки.
func (t *ChainHashTable[K, V]) LongestChain() int {
	best := 0
	for _, head := range t.buckets {
		n := 0
		for p := head; p != nil; p = p.next {
			n++
		}
		best = max(best, n)
	}
	return best
}

// ---------------------- Хеширование кукушки ----------------------

// CuckooHashTable — две таблицы и две хеш-функции. Ключ находится либо в первой
// таблице по h1, либо во второй по h2, поэтому поиск требует не более двух проверок.
type CuckooHashTable[K comparable, V any] struct {
	t1, t2       []cuckooSlot[K, V]
	count        int
	seed1, seed2 maphash.Seed
	stats        HashStats
}

type cuckooSlot[K comparable, V any] struct {
	key   K
	value V
	used  bool
}

const maxKicks = 32

// NewCuckooHashTable создаёт таблицу; capacity — размер каждой из двух таблиц.
func NewCuckooHashTable[K comparable, V any](capacity int) *CuckooHashTable[K, V] {
	if capacity <= 0 {
		capacity = 16
	}
	return &CuckooHashTable[K, V]{
		t1: make([]cuckooSlot[K, V], capacity), t2: make([]cuckooSlot[K, V], capacity),
		seed1: maphash.MakeSeed(), seed2: maphash.MakeSeed(),
	}
}

func (t *CuckooHashTable[K, V]) i1(key K) int {
	return int(maphash.Comparable(t.seed1, key) % uint64(len(t.t1)))
}

func (t *CuckooHashTable[K, V]) i2(key K) int {
	return int(maphash.Comparable(t.seed2, key) % uint64(len(t.t2)))
}

// Get возвращает значение и признак наличия ключа.
func (t *CuckooHashTable[K, V]) Get(key K) (V, bool) {
	t.stats.Probes++
	if s := &t.t1[t.i1(key)]; s.used && s.key == key {
		return s.value, true
	}
	t.stats.Probes++
	if s := &t.t2[t.i2(key)]; s.used && s.key == key {
		return s.value, true
	}
	var zero V
	return zero, false
}

func (t *CuckooHashTable[K, V]) slotOf(key K) *cuckooSlot[K, V] {
	if s := &t.t1[t.i1(key)]; s.used && s.key == key {
		return s
	}
	if s := &t.t2[t.i2(key)]; s.used && s.key == key {
		return s
	}
	return nil
}

// Contains проверяет наличие ключа.
func (t *CuckooHashTable[K, V]) Contains(key K) bool {
	_, ok := t.Get(key)
	return ok
}

// Put вставляет или заменяет значение; true — если ключ новый.
func (t *CuckooHashTable[K, V]) Put(key K, value V) bool {
	if s := t.slotOf(key); s != nil {
		s.value = value
		return false
	}
	if t.count+1 > len(t.t1) { // загрузка не выше 50 %
		t.rehash(len(t.t1) * 2)
	}
	item := cuckooSlot[K, V]{key: key, value: value, used: true}
	for !t.place(&item) {
		t.rehash(len(t.t1) * 2)
	}
	t.count++
	return true
}

// place вставляет элемент, вытесняя занятые ячейки; false — цикл вытеснений.
func (t *CuckooHashTable[K, V]) place(item *cuckooSlot[K, V]) bool {
	for kick := 0; kick < maxKicks; kick++ {
		a := &t.t1[t.i1(item.key)]
		t.stats.Probes++
		if !a.used {
			*a = *item
			return true
		}
		*a, *item = *item, *a
		t.stats.Evictions++
		b := &t.t2[t.i2(item.key)]
		t.stats.Probes++
		if !b.used {
			*b = *item
			return true
		}
		*b, *item = *item, *b
		t.stats.Evictions++
	}
	return false
}

func (t *CuckooHashTable[K, V]) rehash(capacity int) {
	old1, old2 := t.t1, t.t2
	for {
		t.stats.Rehashes++
		t.seed1, t.seed2 = maphash.MakeSeed(), maphash.MakeSeed()
		t.t1 = make([]cuckooSlot[K, V], capacity)
		t.t2 = make([]cuckooSlot[K, V], capacity)
		ok := true
		for _, table := range [][]cuckooSlot[K, V]{old1, old2} {
			for _, s := range table {
				if s.used && !t.place(&s) {
					ok = false
					break
				}
			}
			if !ok {
				break
			}
		}
		if ok {
			return
		}
		capacity *= 2
	}
}

// Remove удаляет ключ; false — если его не было.
func (t *CuckooHashTable[K, V]) Remove(key K) bool {
	if s := t.slotOf(key); s != nil {
		*s = cuckooSlot[K, V]{}
		t.count--
		return true
	}
	return false
}

// Size — число ключей.
func (t *CuckooHashTable[K, V]) Size() int { return t.count }

// LoadFactor — отношение числа ключей к числу ячеек обеих таблиц.
func (t *CuckooHashTable[K, V]) LoadFactor() float64 {
	return float64(t.count) / float64(len(t.t1)+len(t.t2))
}

// Stats — счётчики операций.
func (t *CuckooHashTable[K, V]) Stats() HashStats { return t.stats }

package ds

// HashSet — хеш-множество строк методом цепочек. Перенос HashSet из C++-версии ЛР1
// с хеш-функцией FNV-1a и расширением таблицы при заполнении на 75 %,
// благодаря чему добавление, удаление и проверка выполняются в среднем за O(1).
type HashSet struct {
	table []*setNode
	count int
}

type setNode struct {
	key  string
	next *setNode
}

// NewHashSet создаёт множество с начальной ёмкостью capacity.
func NewHashSet(capacity int) *HashSet {
	if capacity <= 0 {
		capacity = 16
	}
	return &HashSet{table: make([]*setNode, capacity)}
}

func fnv1a(s string) uint32 {
	h := uint32(2166136261)
	for i := 0; i < len(s); i++ {
		h ^= uint32(s[i])
		h *= 16777619
	}
	return h
}

func (s *HashSet) index(key string) int {
	return int(fnv1a(key) % uint32(len(s.table)))
}

func (s *HashSet) rehash(capacity int) {
	old := s.table
	s.table = make([]*setNode, capacity)
	for _, head := range old {
		for p := head; p != nil; {
			next := p.next
			i := s.index(p.key)
			p.next = s.table[i]
			s.table[i] = p
			p = next
		}
	}
}

// Add добавляет элемент; возвращает false, если он уже был.
func (s *HashSet) Add(key string) bool {
	if s.Contains(key) {
		return false
	}
	if s.count+1 > len(s.table)*3/4 {
		s.rehash(len(s.table) * 2)
	}
	i := s.index(key)
	s.table[i] = &setNode{key: key, next: s.table[i]}
	s.count++
	return true
}

// Remove удаляет элемент; возвращает false, если его не было.
func (s *HashSet) Remove(key string) bool {
	i := s.index(key)
	var prev *setNode
	for p := s.table[i]; p != nil; prev, p = p, p.next {
		if p.key == key {
			if prev == nil {
				s.table[i] = p.next
			} else {
				prev.next = p.next
			}
			s.count--
			return true
		}
	}
	return false
}

// Contains проверяет наличие элемента.
func (s *HashSet) Contains(key string) bool {
	for p := s.table[s.index(key)]; p != nil; p = p.next {
		if p.key == key {
			return true
		}
	}
	return false
}

// Size — число элементов.
func (s *HashSet) Size() int { return s.count }

// All возвращает все элементы (порядок не определён).
func (s *HashSet) All() []string {
	out := make([]string, 0, s.count)
	for _, head := range s.table {
		for p := head; p != nil; p = p.next {
			out = append(out, p.key)
		}
	}
	return out
}

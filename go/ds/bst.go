package ds

// BST — бинарное дерево поиска целых чисел без балансировки (задание 5).
type BST struct {
	root     *bstNode
	cnt      int
	maxDepth int
}

type bstNode struct {
	val         int64
	left, right *bstNode
}

// NewBST создаёт пустое дерево.
func NewBST() *BST { return &BST{} }

// Insert добавляет значение и возвращает глубину нового узла (корень — 1)
// или 0, если значение уже было в дереве.
func (t *BST) Insert(x int64) int {
	if t.root == nil {
		t.root = &bstNode{val: x}
		t.cnt, t.maxDepth = 1, 1
		return 1
	}
	cur, depth := t.root, 1
	for {
		if x == cur.val {
			return 0
		}
		depth++
		next := &cur.right
		if x < cur.val {
			next = &cur.left
		}
		if *next == nil {
			*next = &bstNode{val: x}
			t.cnt++
			if depth > t.maxDepth {
				t.maxDepth = depth
			}
			return depth
		}
		cur = *next
	}
}

// Contains проверяет наличие значения.
func (t *BST) Contains(x int64) bool {
	for cur := t.root; cur != nil; {
		if x == cur.val {
			return true
		}
		if x < cur.val {
			cur = cur.left
		} else {
			cur = cur.right
		}
	}
	return false
}

// Size — число узлов.
func (t *BST) Size() int { return t.cnt }

// Height — число уровней дерева, O(1).
func (t *BST) Height() int { return t.maxDepth }

// HeightRecursive — контрольный подсчёт высоты обходом, O(n).
func (t *BST) HeightRecursive() int { return height(t.root) }

func height(n *bstNode) int {
	if n == nil {
		return 0
	}
	return 1 + max(height(n.left), height(n.right))
}

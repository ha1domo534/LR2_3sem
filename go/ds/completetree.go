package ds

// CompleteBinaryTree — полное бинарное дерево (вариант дерева ЛР1), перенос
// C++-версии. Узлы добавляются слева направо по уровням.
type CompleteBinaryTree struct {
	root *treeNode
	cnt  int
}

type treeNode struct {
	val         string
	left, right *treeNode
}

// NewCompleteBinaryTree создаёт пустое дерево.
func NewCompleteBinaryTree() *CompleteBinaryTree { return &CompleteBinaryTree{} }

// Insert добавляет значение в первую свободную позицию. Путь к позиции
// определяется двоичной записью номера нового узла (нумерация с 1).
func (t *CompleteBinaryTree) Insert(x string) {
	n := &treeNode{val: x}
	t.cnt++
	if t.cnt == 1 {
		t.root = n
		return
	}
	bit := 1
	for bit <= t.cnt {
		bit <<= 1
	}
	bit >>= 2
	cur := t.root
	for ; bit > 1; bit >>= 1 {
		if t.cnt&bit != 0 {
			cur = cur.right
		} else {
			cur = cur.left
		}
	}
	if t.cnt&1 != 0 {
		cur.right = n
	} else {
		cur.left = n
	}
}

// Size — число узлов.
func (t *CompleteBinaryTree) Size() int { return t.cnt }

// All возвращает значения по уровням (обход в ширину).
func (t *CompleteBinaryTree) All() []string {
	out := make([]string, 0, t.cnt)
	if t.root == nil {
		return out
	}
	queue := []*treeNode{t.root}
	for len(queue) > 0 {
		n := queue[0]
		queue = queue[1:]
		out = append(out, n.val)
		if n.left != nil {
			queue = append(queue, n.left)
		}
		if n.right != nil {
			queue = append(queue, n.right)
		}
	}
	return out
}

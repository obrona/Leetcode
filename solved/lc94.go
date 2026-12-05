//go:build ignore

package main

import "fmt"

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

func inorderTraversal(root *TreeNode) []int {
	out := make([]int, 0)

	var dfs func(node *TreeNode)
	dfs = func(node *TreeNode) {
		if node == nil {
			return
		}
		dfs(node.Left)
		out = append(out, node.Val)
		dfs(node.Right)
	}

	dfs(root)
	return out
}

func main() {
	t1 := TreeNode{1, &TreeNode{0, nil, nil}, &TreeNode{2, nil, nil}}
	ans := inorderTraversal(&t1)
	fmt.Println(ans)
}

//go:build ignore

package main

import "fmt"

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

func flatten(root *TreeNode) {
	var front *TreeNode
	var back *TreeNode

	var dfs func(*TreeNode)
	dfs = func(node *TreeNode) {
		if node == nil {
			return
		}

		l, r := node.Left, node.Right
		if front == nil {
			front = node
			back = node
		} else {
			back.Right = node
			back = node
		}
		node.Left = nil

		dfs(l)
		dfs(r)
	}

	dfs(root)
}

func main() {
	root := &TreeNode{1, &TreeNode{0, nil, nil}, &TreeNode{2, nil, nil}}
	flatten(root)

	for root != nil {
		fmt.Println(root.Val)
		root = root.Right
	}
}

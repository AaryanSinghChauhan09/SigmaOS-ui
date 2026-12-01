//go:build !linux

package sigmaos

import "os/exec"

func dieWithParent(*exec.Cmd) {}

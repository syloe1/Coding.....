// https://leetcode.cn/problems/masking-personal-information/description/
package main

import (
	"strings"
	"unicode"
)

func maskPII(s string) string {
	atIdx := strings.Index(s, "@")
	if atIdx != -1 {
		name := s[:atIdx]
		domain := s[atIdx:]
		name = strings.ToLower(name)
		domain = strings.ToLower(domain)
		f := string(name[0])
		l := string(name[len(name)-1])
		return f + "*****" + l + domain
	}
	var digits []rune
	for _, r := range s {
		if unicode.IsDigit(r) {
			digits = append(digits, r)
		}
	}
	n := len(digits)
	ccLen := n - 10
	suffix := string(digits[n-4:])
	base := "***-***-" + suffix
	if ccLen == 0 {
		return base
	}
	return "+" + strings.Repeat("*", ccLen) + "-" + base
}

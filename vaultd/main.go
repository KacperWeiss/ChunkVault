// Command vaultd is the storage server for chunkvault: it receives encrypted chunk objects
// and snapshots over TCP and stores them in a repository directory. See ../docs/PROTOCOL.md.
//
// Day 5 in ../docs/PLAN.md: frame parsing, HELLO/HAS/PUT/COMMIT, timeouts, graceful shutdown.
package main

import (
	"flag"
	"log"
	"net"
)

func main() {
	addr := flag.String("listen", ":7070", "address to listen on")
	repo := flag.String("repo", "./vault", "repository directory")
	flag.Parse()

	ln, err := net.Listen("tcp", *addr)
	if err != nil {
		log.Fatalf("listen: %v", err)
	}
	log.Printf("vaultd listening on %s, repo %s", ln.Addr(), *repo)

	for {
		conn, err := ln.Accept()
		if err != nil {
			log.Printf("accept: %v", err)
			continue
		}
		go handle(conn)
	}
}

// handle serves one client connection.
// TODO(day 5): read frames, dispatch by message type, enforce limits and deadlines.
func handle(conn net.Conn) {
	defer conn.Close()
	log.Printf("connection from %s (protocol not implemented yet)", conn.RemoteAddr())
}

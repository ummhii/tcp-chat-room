# TCP Chat Room

A simple TCP-based chat room application for linux built with C++20, 
featuring a client-server architecture for real-time messaging.

## Overview

This is a simple hobby project I have made to learn TCP/IP stack, it implements a multi-client chat room where users can
connect to a server and exchange messages in real-time. 
The server manages all client connections using **multithreading** (each client 
runs in a dedicated thread), broadcasts messages to all participants, 
and handles client disconnections gracefully. The application uses raw 
**TCP sockets** and **POSIX system calls** (`socket()`, `bind()`, `listen()`, 
`accept()`, `connect()`, `read()`, `write()`) for low-level, reliable 
communication between clients and the server.

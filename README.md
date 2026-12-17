# Secure Multi-Client HTTPS Server

## Project Overview

The Secure Multi-Client HTTPS Server is a C-based web server that uses SSL/TLS encryption to provide secure communication between clients and the server.

It uses OpenSSL to establish secure HTTPS connections and Winsock for network communication.

## Features

- HTTPS communication using SSL/TLS.
- SSL certificate and private key support.
- Secure client-server communication.
- HTTP GET request handling.
- Basic website routing.
- Error handling for invalid requests.
- Multi-client server architecture (concurrent handling is still under development).

## Technologies Used

- C Programming Language
- OpenSSL
- Winsock2
- Visual Studio Code
- GCC Compiler
- HTML and CSS

## Project Structure

```text
MultiClient_HTTP_Server/
│
├── certs/
│   ├── openssl.cnf
│   ├── server.crt
│   └── server.key
│
├── server.c
├── Makefile
├── README.md
├── .gitignore
├── index.html
├── about.html
├── script.js
└── style.css
```

## SSL Certificate Generation

Generate a self-signed SSL certificate and private key using OpenSSL:

```bash
openssl req -x509 -newkey rsa:2048 -keyout certs/server.key -out certs/server.crt -days 365 -nodes -config certs/openssl.cnf
```

## Compilation

Compile the project using:

```bash
make
```

## Run the Server

```bash
./server.exe
```

## Access the Server

Open your browser and visit:

```text
https://localhost:8080
```

A browser security warning may appear because the project uses a self-signed certificate. This is expected during local testing.

## Security

SSL/TLS encrypts communication between the client and server.

**Important:** Never upload the private key (`certs/server.key`) to GitHub.

## Project Purpose

The purpose of this project is to understand secure network communication, HTTPS, SSL/TLS certificates, socket programming, and encrypted client-server communication.
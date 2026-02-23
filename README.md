# rawsniff

A raw socket packet sniffer written in C for Linux. Captures live network traffic and parses it layer by layer — Ethernet → IPv4 → TCP/UDP — without using libpcap or any external libraries.

Built to understand how network protocols actually work at the byte level.

---

## How It Works

The sniffer opens a raw socket with `AF_PACKET` and `SOCK_RAW`, which tells the kernel to hand us every packet on the network interface before any filtering. From there, each packet is parsed manually:

- **Ethernet header** — extracts source/destination MAC addresses and the EtherType field to identify the next layer protocol
- **IPv4 header** — extracts source/destination IPs, protocol number (TCP/UDP/ICMP), and TTL. Uses `ihl * 4` to correctly calculate the header size since IPv4 headers have variable length
- **TCP header** — extracts ports, sequence number, and flags (SYN, ACK, FIN, RST)
- **UDP header** — extracts ports and datagram length

All multi-byte fields are converted from network byte order (big-endian) to host byte order using `ntohs()`/`ntohl()`.

---

## Requirements

- Linux (tested on Kali Linux)
- GCC
- Root privileges (raw sockets require `CAP_NET_RAW`)

---

## Build

```bash
gcc sniffer.c -o sniffer
```

---

## Usage

```bash
sudo ./sniffer
```

> Must be run as root. Raw socket creation will fail without it.

---

## Example Output

```
-----------------------------
Source MAC: dc:97:ba:80:94:c2
Dest MAC:   94:c2:00:00:ed:10
EtherType:  0x0800

Source IP:  10.122.149.3
Dest IP:    57.144.55.32
Protocol:   6
TTL:        64

--- TCP ---
Src Port: 60408
Dst Port: 443
Seq:      546814135
Flags:    SYN=0 ACK=1 FIN=0 RST=0

-----------------------------
Source MAC: dc:97:ba:80:94:c2
Dest MAC:   94:c2:00:00:ed:10
EtherType:  0x0800

Source IP:  10.122.149.3
Dest IP:    10.122.149.47
Protocol:   17
TTL:        64

--- UDP ---
Src Port: 59413
Dst Port: 53
Length:   36
```

In the above output, the first packet is an HTTPS connection (TCP port 443) and the second is a DNS query (UDP port 53).

---

## What I Learned

- How raw sockets work and why they require root — the kernel normally hands packets only to the appropriate process, but `SOCK_RAW` bypasses that
- Network byte order and why endianness matters when reading multi-byte fields off the wire
- The actual structure of Ethernet frames, IPv4 headers, and transport layer headers — the same structures Wireshark parses under the hood
- Why `ihl * 4` is necessary — IPv4 headers aren't fixed-size due to optional fields, so you can't blindly use `sizeof(struct iphdr)`
- How DNS works at the packet level — request and response on UDP port 53

---

## Planned

- [ ] Protocol filter flags (`-p tcp`, `-p udp`)
- [ ] IPv6 support (`EtherType 0x86dd`)
- [ ] ICMP parsing
- [ ] Port-based filtering (`--port 443`)
- [ ] Log output to file

---

## Disclaimer

This tool is intended for educational use on networks you own or have explicit permission to monitor. Capturing traffic on networks without authorization is illegal.

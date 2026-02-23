#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

int main() {
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    unsigned char buffer[65536];
    struct sockaddr saddr;
    socklen_t saddr_len = sizeof(saddr);

    while (1) {
	    printf("\n-----------------------------\n");
	    int data_size = recvfrom(sockfd, buffer, sizeof(buffer), 0, &saddr, &saddr_len);
        if (data_size < 0) {
            perror("recvfrom");
            exit(1);
        }
	struct ethhdr *eth = (struct ethhdr *)buffer;

	printf("New pkt of %d bytes\n", data_size);
	printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
    	eth->h_source[0], eth->h_source[1], eth->h_source[2],
    	eth->h_source[3], eth->h_source[4], eth->h_source[5]);

	printf("Dest MAC:   %02x:%02x:%02x:%02x:%02x:%02x\n",
    	eth->h_dest[0], eth->h_dest[1], eth->h_dest[2],
    	eth->h_dest[3], eth->h_dest[4], eth->h_dest[5]);

	printf("EtherType:  0x%04x\n\n", ntohs(eth->h_proto));

	if (ntohs(eth->h_proto) == ETH_P_IP) {
    		struct iphdr *ip = (struct iphdr *)(buffer + sizeof(struct ethhdr));

    		struct in_addr src, dst;
    		src.s_addr = ip->saddr;
    		dst.s_addr = ip->daddr;

    		printf("Source IP:  %s\n", inet_ntoa(src));
    		printf("Dest IP:    %s\n", inet_ntoa(dst));
    		printf("Protocol:   %d\n", ip->protocol);
    		printf("TTL:        %d\n\n", ip->ttl);

		unsigned char *transport = (unsigned char *)ip + (ip->ihl * 4);

		if (ip->protocol == 6) {  // TCP
    			struct tcphdr *tcp = (struct tcphdr *)transport;
    			printf("--- TCP ---\n");
    			printf("Src Port: %d\n", ntohs(tcp->source));
    			printf("Dst Port: %d\n", ntohs(tcp->dest));
    			printf("Seq:      %u\n", ntohl(tcp->seq));
    			printf("Flags:    SYN=%d ACK=%d FIN=%d RST=%d\n\n",
        		tcp->syn, tcp->ack, tcp->fin, tcp->rst);

		} else if (ip->protocol == 17) {  // UDP
    			struct udphdr *udp = (struct udphdr *)transport;
    			printf("--- UDP ---\n");
    			printf("Src Port: %d\n", ntohs(udp->source));
    			printf("Dst Port: %d\n", ntohs(udp->dest));
    			printf("Length:   %d\n\n", ntohs(udp->len));
		}
	}
    }

    close(sockfd);
    return 0;
}

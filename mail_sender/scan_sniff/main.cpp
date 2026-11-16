
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)

#if	defined(_WIN32)	|| defined(_WIN64)
# if  defined(_WINDOWS_) &&	!defined(_WINSOCK2API_)
#  error "Must stay	before windows.h!"
# endif
# include <winsock2.h>
# include <ws2tcpip.h>
# include <ws2def.h>
# include <ws2ipdef.h>
# include <wchar.h>


#define	gai_strerror gai_strerrorA



#define	SHUT_RD	   SD_RECEIVE
#define	SHUT_WR	   SD_SEND
#define	SHUT_RDWR  SD_BOTH

# pragma comment(lib, "Ws2_32.lib")
# pragma comment(lib, "Mswsock.lib")


# ifndef WSA_VERSION
#  define WSA_VERSION MAKEWORD(2, 2)
# endif

# include <io.h>
static struct _wsa_data
{
	LPWSADATA wsa;
	_wsa_data()
	{
		static WSADATA wd;
		WSAStartup(WSA_VERSION, &wd);
		wsa = &wd;
	}
	~_wsa_data()
	{
		WSACleanup();
	}
} wsa_data;


#define	MSG_NOSIGNAL 0
#define poll WSAPoll

#include <wpcapi.h>

#else
# include <stdio.h>
# include <sys/types.h>
# include <sys/socket.h>
# include <netinet/in.h>
# include <arpa/inet.h>
# include <netdb.h>
# include <unistd.h>
# include <poll.h>
# include <sys/ioctl.h>
# include <fcntl.h>
# include <unistd.h>
# include <sys/wait.h>
# include<netinet/tcp.h> //Provides declarations for tcp header
# include<netinet/ip.h>  //Provides declarations for ip header
# define closesocket(socket)  close(socket)

#endif



#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <string>
#include <stdint.h>
#include <signal.h>

#include <chrono>
#include <vector>
#if defined(_WIN32) || defined(_WIN64)
#include <pcap.h>
#include <pcap/pcap.h>
#endif

#include "utils.h"


#pragma pack(push)
#pragma pack(1)

typedef union conn_addr_t {
	struct sockaddr_in addr4;
	struct sockaddr_in6 addr6;
} conn_addr_t;


typedef struct prt_rng {
	int start_range;
	int end_range;

	unsigned char is_udp:1;
	unsigned char is_tcp:1;
	unsigned char is_only_start_range:1;
} prt_rng;

typedef struct ip_host_addr {
	char* str;
	conn_addr_t addr;
} ip_host_addr;




#pragma pack(pop)

#pragma pack(push)
#pragma pack(1)

#define ETH_TYPE_IP 0x0800
#define ETH_TYPE_IP6 0x86DD



template<typename NumT, bool ByteOrderBigEndiean>
class ByteOrderNum {
	NumT val;
public:
	typedef NumT Type;
	operator NumT() const {
		NumT v;
		if (ByteOrderBigEndiean) {
			for (intptr_t i = 0; i < sizeof(NumT); i++)
				v = (v << 8) | ((uint8_t*)&val)[i];
		} else {
			for (intptr_t i = sizeof(NumT) - 1; i >= 0; i--)
				v = (v << 8) | ((uint8_t*)&val)[i];
		}
		return v;
	}

	NumT operator=(NumT n) {
		NumT v = n;
		if (ByteOrderBigEndiean) {
			for (intptr_t i = sizeof(NumT) - 1; i >= 0; i--, v >>= 8)
				((uint8_t*)&val)[i] = v & 0xff;
		} else {
			for (intptr_t i = 0; i < sizeof(NumT); i++, v >>= 8)
				((uint8_t*)&val)[i] = v & 0xff;
		}
		return n;
	}
};

template<typename NumT, size_t BitOff, size_t BitLen>
class BitField {
	NumT val;
	static const NumT Filt1 = (NumT(-1) >> BitOff) & (NumT(-1) << ((sizeof(NumT) * 8) - (BitOff + BitLen)));
	static const NumT Filt2 = ~Filt1;
	static const NumT ShrB = (sizeof(NumT) * 8) - (BitOff + BitLen);
public:
	operator NumT() { return (val & Filt1) >> ShrB; }
	NumT operator=(NumT n) { val = (val & Filt2) | (Filt1 & (n << ShrB)); return n; }
};

template<typename T, bool ByteOrderBigEndiean, size_t BitOff, size_t BitLen>
class BitField<ByteOrderNum<T, ByteOrderBigEndiean>, BitOff, BitLen> {
	ByteOrderNum<T, ByteOrderBigEndiean> val;
	static const T Filt1 = (T(-1) >> BitOff) & (T(-1) << ((sizeof(T) * 8) - (BitOff + BitLen)));
	static const T Filt2 = ~Filt1;
	static const T ShrB = (sizeof(T) * 8) - (BitOff + BitLen);
public:
	operator T() { return (val & Filt1) >> ShrB; }
	T operator=(T n) { val = (val & Filt2) | (Filt1 & (n << ShrB)); return n; }
};

typedef struct ethheader_t {
	uint8_t dmac[6];
	uint8_t smac[6];
	ByteOrderNum<uint16_t, true> type;
} ethheader_t;

typedef struct ipheader_t {
	union {
		BitField<ByteOrderNum<uint8_t, true>, 0, 4> version;
		BitField<ByteOrderNum<uint8_t, true>, 4, 4> ihl;
	};
	union {
		BitField<ByteOrderNum<uint8_t, true>, 0, 6> dscp;
		BitField<ByteOrderNum<uint8_t, true>, 6, 2> ecn;
	};

	ByteOrderNum<uint16_t, true> len;
	ByteOrderNum<uint16_t, true> id;
	union {
		BitField<ByteOrderNum<uint16_t, true>, 0, 1> reserv;
		BitField<ByteOrderNum<uint16_t, true>, 1, 1> nofr;
		BitField<ByteOrderNum<uint16_t, true>, 2, 1> hasfr;
		BitField<ByteOrderNum<uint16_t, true>, 3, 13> offset;
	};
	uint8_t  ttl;
	uint8_t  protocol;
	ByteOrderNum<uint16_t, true> check;
	ByteOrderNum<uint32_t, true> saddr;
	ByteOrderNum<uint32_t, true> daddr;
} ipheader_t;

typedef struct ip6header_t {
	union {
		BitField<ByteOrderNum<uint32_t, true>, 0, 4> version;
		BitField<ByteOrderNum<uint32_t, true>, 4, 8> traffic_class;
		BitField<ByteOrderNum<uint32_t, true>, 12, 20> flow_label;
	};
	ByteOrderNum<uint16_t, true> len;
	uint8_t  protocol;
	uint8_t  hop_limit;

	uint8_t saddr[16];
	uint8_t daddr[16];
} ip6header_t;

typedef struct tcpheader_t {
	ByteOrderNum<uint16_t, true> source;
	ByteOrderNum<uint16_t, true> dest;
	ByteOrderNum<uint32_t, true> seq;
	ByteOrderNum<uint32_t, true> ack_seq;
	union {
		BitField<ByteOrderNum<uint16_t, true>, 0, 4> thl;
		BitField<ByteOrderNum<uint16_t, true>, 4, 4> res1;
		//BitField<ByteOrderNum<uint16_t, true>, 7, 1> ns;

		BitField<ByteOrderNum<uint16_t, true>, 8, 1> cwr;
		BitField<ByteOrderNum<uint16_t, true>, 9, 1> ece;
		BitField<ByteOrderNum<uint16_t, true>, 10, 1> urg;
		BitField<ByteOrderNum<uint16_t, true>, 11, 1> ack;
		BitField<ByteOrderNum<uint16_t, true>, 12, 1> psh;
		BitField<ByteOrderNum<uint16_t, true>, 13, 1> rst;
		BitField<ByteOrderNum<uint16_t, true>, 14, 1> syn;
		BitField<ByteOrderNum<uint16_t, true>, 15, 1> fin;
	};
	ByteOrderNum<uint16_t, true> window;
	ByteOrderNum<uint16_t, true> check;
	ByteOrderNum<uint16_t, true> urg_ptr;
} tcpheader_t;

typedef struct udpheader_t {
	ByteOrderNum<uint16_t, true> source;
	ByteOrderNum<uint16_t, true> dest;
	ByteOrderNum<uint16_t, true> len;
	ByteOrderNum<uint16_t, true> check;
} udpheader_t;

#pragma pack(pop)


#define MAX_RECV_SIZE    0x10000
#define PKT_BUF_SIZE 65536


static prt_rng **scan_ports = NULL;
static prt_rng **sniff_ports = NULL;
static int scan_ports_count = 0;
static int sniff_ports_count = 0;

static ip_host_addr **IpAdresses = NULL;
static int CountAdresses = 0;

static int is_sniff_ipv4 = 0;
static int is_sniff_ipv6 = 0;

static int is_sniff_raw = 0;
static int is_only_syn_paket = 0;
static int is_recieve_from_any_address = 0;
static int is_scan_global_net = 0;
static int wait_connect = 2000; //2000 millisecods (2 sec)
static int scan_wait_time = 400;
static int scan_wait_each_send_to = 10;
static uint32_t x, y, z, w;

static void rand_init(void){
	x = time(NULL);
#if defined(_WIN32) || defined(_WIN64)
	y = 234;
#else
	y = getpid() ^ getppid();
#endif
	z = clock();
	w = z ^ y;
}

static uint32_t rand_next(void) //period 2^96-1
{
	uint32_t t = x;
	t ^= t << 11;
	t ^= t >> 8;
	x = y; y = z; z = w;
	w ^= w >> 19;
	w ^= t;
	return w;
}


static int tcp_connect(
	const char* addr,
	int port
) {
	int s = -1;
	char prt_str[64];
	prt_str[0] = '\0';
	addrinfo hi = { 0 }, *ah = NULL, *i;

	hi.ai_family = AF_UNSPEC;
	hi.ai_socktype = SOCK_STREAM; // SOCK_STREAM;
	hi.ai_protocol = IPPROTO_TCP; // IPPROTO_TCP;
	hi.ai_flags = 0;//AI_ALL;
	snprintf(prt_str, sizeof(prt_str) - 1, "%i", port);
	int res;
	if ((res = getaddrinfo(((addr != NULL) && (*addr != '\0')) ? addr : (const char*)NULL, prt_str, &hi, &ah)) != 0) {
		return -1;
	}

	for (i = ah; i != NULL; i = i->ai_next) {
		if ((s = socket(i->ai_family, i->ai_socktype, i->ai_protocol)) == -1)
			continue;
		if (connect(s, i->ai_addr, i->ai_addrlen) != -1)
			break;
		closesocket(s);
	}
	if (i == NULL) {
		if (ah != NULL)
			freeaddrinfo(ah);
		return -1;
	}
	if (ah != NULL)
		freeaddrinfo(ah);
	return s;
}


static bool get_local_ip_adress(conn_addr_t* dest, bool is_ip6 = false) {
	//https://duckduckgo.com/?q=C%2B%2B+get+local+address&ia=web
	//https://stackoverflow.com/questions/122208/how-can-i-get-the-ip-address-of-a-local-computer
	//////WinPCAP
	//https://www.winpcap.org/docs/docs_40_2/html/group__wpcap__tut8.html
	//https://www.winpcap.org/docs/docs_412/html/main.html - !!!!
	//https://www.winpcap.org/docs/
	//https://github.com/patmarion/winpcap - pcap libs for compile

	int fd = tcp_connect((is_ip6)? "2001:4860:4860::8888":"8.8.8.8", 53);
	if (fd == -1)
		return false;

	socklen_t addr_len = sizeof(conn_addr_t);
	getsockname(fd, (struct sockaddr*)&dest->addr4, &addr_len);
	closesocket(fd);
	return true;
}

static uint32_t get_random_ip(){
	uint32_t tmp;
	uint8_t o1, o2, o3, o4;


	//return (192 << 0) | (168 << 8) | (1 << 16) | (215 << 24);
	do
	{
		tmp = rand_next();

		o1 = tmp & 0xff;
		o2 = (tmp >> 8) & 0xff;
		o3 = (tmp >> 16) & 0xff;
		o4 = (tmp >> 24) & 0xff;
	} while (o1 == 127 ||                         // 127.0.0.0/8      - Loopback
		(o1 == 0) ||                              // 0.0.0.0/8        - Invalid address space
		(o1 == 3) ||                              // 3.0.0.0/8        - General Electric Company
		(o1 == 15 || o1 == 16) ||                 // 15.0.0.0/7       - Hewlett-Packard Company
		(o1 == 56) ||                             // 56.0.0.0/8       - US Postal Service
		(o1 == 10) ||                             // 10.0.0.0/8       - Internal network
		(o1 == 192 && o2 == 168) ||               // 192.168.0.0/16   - Internal network
		(o1 == 172 && o2 >= 16 && o2 < 32) ||     // 172.16.0.0/14    - Internal network
		(o1 == 100 && o2 >= 64 && o2 < 127) ||    // 100.64.0.0/10    - IANA NAT reserved
		(o1 == 169 && o2 > 254) ||                // 169.254.0.0/16   - IANA NAT reserved
		(o1 == 198 && o2 >= 18 && o2 < 20) ||     // 198.18.0.0/15    - IANA Special use
		(o1 >= 224) ||                            // 224.*.*.*+       - Multicast
		(o1 == 6 || o1 == 7 || o1 == 11 || o1 == 21 || o1 == 22 || o1 == 26 || o1 == 28 || o1 == 29 || o1 == 30 || o1 == 33 || o1 == 55 || o1 == 214 || o1 == 215) // Department of Defense
		);

	return (o1 << 0) | (o2 << 8) | (o3 << 16) | (o4 << 24);
}


uint16_t checksum_generic(uint16_t *addr, uint32_t count){
	register unsigned long sum = 0;

	for (sum = 0; count > 1; count -= 2)
		sum += *addr++;
	if (count == 1)
		sum += (char)*addr;

	sum = (sum >> 16) + (sum & 0xFFFF);
	sum += (sum >> 16);

	return ~sum;
}

#if !defined(_WIN32) && !defined(_WIN64)

uint16_t checksum_tcpudp(struct iphdr *iph, void *buff, uint16_t data_len, int len) {
	const uint16_t *buf = (const uint16_t *)buff;
	uint32_t ip_src = iph->saddr;
	uint32_t ip_dst = iph->daddr;
	uint32_t sum = 0;
	int length = len;

	while (len > 1)
	{
		sum += *buf;
		buf++;
		len -= 2;
	}

	if (len == 1)
		sum += *((uint8_t *)buf);

	sum += (ip_src >> 16) & 0xFFFF;
	sum += ip_src & 0xFFFF;
	sum += (ip_dst >> 16) & 0xFFFF;
	sum += ip_dst & 0xFFFF;
	sum += htons(iph->protocol);
	sum += data_len;

	while (sum >> 16)
		sum = (sum & 0xFFFF) + (sum >> 16);

	return ((uint16_t)(~sum));
}

#endif

static int sniff(bool is_ip6 = false) {
	

	ipheader_t *iph;
	ip6header_t *ip6h;
	tcpheader_t *tcph;
	udpheader_t *udph;
	conn_addr_t local_address;
	char saddr_buf[128];
	char daddr_buf[128];
	uint8_t* pkt_buf;

	bool is_use_local_address = true;
	int af = (is_ip6)? AF_INET6 : AF_INET;
#if defined(_WIN32) || defined(_WIN64)
	char *dev, errbuf[PCAP_ERRBUF_SIZE];
	pcap_t *pcap_handle;
	struct bpf_program filter;
	


	dev = pcap_lookupdev(errbuf);
	if (dev == NULL)
		return -1;

	pcap_handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
	if (pcap_handle == NULL) {
		fprintf(stderr, "\nError: pcap_open_live() == NULL (Maybe not have administrative or root rights)\n");
		return -1;
	}

#else
	int sock = socket(
		af,
		SOCK_RAW,
		IPPROTO_TCP
	);
	if (sock == -1) {
		fprintf(stderr, "\nError: socket() == -1 (Maybe not have administrative or root rights)\n");
		return -1;
	}
	pkt_buf = (uint8_t*)malloc(PKT_BUF_SIZE);
#endif


	memset(&local_address, 0, sizeof(local_address)); //0x9c01a8c0

	if (CountAdresses < 1) {
		get_local_ip_adress(&local_address, is_ip6);
		is_use_local_address = true;
	} else {
		is_use_local_address = false;
	}

#if defined(_WIN32) || defined(_WIN64)
	if (pcap_compile(pcap_handle, &filter, (is_ip6)?"ip6": "ip", 1, 0)) {
		pcap_close(pcap_handle);
		return -1;
	}

	if (pcap_setfilter(pcap_handle, &filter)) {
		pcap_close(pcap_handle);
		return -1;
	}
#else   
	{
		int Fl = 1;
		setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &Fl, sizeof(Fl));
	}
#endif

	while (true) {
#if defined(_WIN32) || defined(_WIN64)
		struct pcap_pkthdr* hdr;
		const u_char* pkt;
		int res = pcap_next_ex(pcap_handle, &hdr, &pkt);
		if (res != 1)
			continue;
		if (hdr->caplen < ((is_ip6)? (sizeof(ethheader_t) + sizeof(ip6header_t) + sizeof(udpheader_t)) : (sizeof(ethheader_t) + sizeof(ipheader_t) + sizeof(udpheader_t))))
			continue;
		ethheader_t* eth = (ethheader_t*)pkt;
		if (eth->type != ((is_ip6)? ETH_TYPE_IP6: ETH_TYPE_IP))
			continue;

		int pkt_size = hdr->caplen - sizeof(ethheader_t);
		pkt_buf = ((uint8_t*)pkt) + sizeof(ethheader_t);

#else
		int pkt_size = recv(sock, (char*)pkt_buf, PKT_BUF_SIZE, 0);
		if (is_ip6) {
			if (pkt_size < sizeof(ip6header_t))
				continue;
		} else {
			if (pkt_size < sizeof(ipheader_t))
				continue;
		}
#endif
		iph = NULL;
		ip6h = NULL;


		if (!is_ip6 && (((ipheader_t*)pkt_buf)->version == 4)) {
			iph = (ipheader_t*)pkt_buf;
		} else if (is_ip6 && (((ip6header_t*)pkt_buf)->version == 6)) {
			ip6h = (ip6header_t*)pkt_buf;
		} else {
			continue;
		}

		if (!is_recieve_from_any_address) {
			if (ip6h) { //is dest address IPv6
				if (is_use_local_address) {
					if (memcmp(&local_address.addr6.sin6_addr, ip6h->daddr, sizeof(ip6h->daddr)) != 0)
						continue;
				} else {
					for (int i = 0; i < CountAdresses; i++) {
						if (memcmp(&IpAdresses[i]->addr.addr6.sin6_addr, ip6h->daddr, sizeof(ip6h->daddr)) == 0)
							goto lbl_out;
					}
					continue;
				lbl_out:;
				}
			} else {
				uint32_t dest_ip = *((uint32_t*)&iph->daddr);
				if (is_use_local_address) {
					if (local_address.addr4.sin_addr.s_addr != dest_ip)
						continue;
				} else {
					for (int i = 0; i < CountAdresses; i++) {
						if (IpAdresses[i]->addr.addr4.sin_addr.s_addr == dest_ip)
							goto lbl_out1;
					}
					continue;
				lbl_out1:;
				}
			}

		}
		prt_rng* port_range = NULL;
		if (((ip6h != NULL) && (ip6h->protocol == IPPROTO_TCP)) || ((iph != NULL) && (iph->protocol == IPPROTO_TCP))) {
			if (ip6h) {
				if (pkt_size < (sizeof(ip6header_t) + sizeof(tcpheader_t)))
					continue;
				tcph = (tcpheader_t*)(ip6h + 1);
			} else {
				if (pkt_size < (sizeof(ipheader_t) + sizeof(tcpheader_t)))
					continue;
				tcph = (tcpheader_t*)(iph + 1);
			}
			uint16_t dest_port = tcph->dest;
			
			if (is_only_syn_paket && !tcph->syn)
				continue;

			for (int j = 0; j < sniff_ports_count; j++) {
				if (sniff_ports[j]->is_tcp && (sniff_ports[j]->start_range <= dest_port) && (dest_port <= sniff_ports[j]->end_range)) {
					port_range = sniff_ports[j];
					break;
				}
			}
			if (port_range == NULL)
				continue;
			if (ip6h) {
				daddr_buf[0] = saddr_buf[0] = '\0';
				inet_ntop(AF_INET6, ip6h->saddr, saddr_buf, sizeof(saddr_buf) - 1);
				inet_ntop(AF_INET6, ip6h->daddr, daddr_buf, sizeof(daddr_buf) - 1);
			} else {
				daddr_buf[0] = saddr_buf[0] = '\0';
				inet_ntop(AF_INET, &iph->saddr, saddr_buf, sizeof(saddr_buf) - 1);
				inet_ntop(AF_INET, &iph->daddr, daddr_buf, sizeof(daddr_buf) - 1);
			}
			locked_printf(stdout, "%s %u %s %u\n", saddr_buf, (unsigned)tcph->source, daddr_buf, (unsigned)tcph->dest);
		} else if (((ip6h != NULL) && (ip6h->protocol == IPPROTO_UDP)) || ((iph != NULL) && (iph->protocol == IPPROTO_UDP))) {
			if (ip6h) {
				if (pkt_size < (sizeof(ip6header_t) + sizeof(udpheader_t)))
					continue;
				udph = (udpheader_t*)(ip6h + 1);
			} else {
				if (pkt_size < (sizeof(ipheader_t) + sizeof(udpheader_t)))
					continue;
				udph = (udpheader_t*)(iph + 1);
			}
			uint16_t dest_port = udph->dest;

			for (int j = 0; j < sniff_ports_count; j++) {
				if (sniff_ports[j]->is_udp && (sniff_ports[j]->start_range <= dest_port) && (dest_port <= sniff_ports[j]->end_range)) {
					port_range = sniff_ports[j];
					break;
				}
			}

			if (port_range == NULL)
				continue;
			if (ip6h) {
				daddr_buf[0] = saddr_buf[0] = '\0';
				inet_ntop(AF_INET6, ip6h->saddr, saddr_buf, sizeof(saddr_buf) - 1);
				inet_ntop(AF_INET6, ip6h->daddr, daddr_buf, sizeof(daddr_buf) - 1);
			} else {
				daddr_buf[0] = saddr_buf[0] = '\0';
				inet_ntop(AF_INET, &iph->saddr, saddr_buf, sizeof(saddr_buf) - 1);
				inet_ntop(AF_INET, &iph->daddr, daddr_buf, sizeof(daddr_buf) - 1);
			}
			locked_printf(stdout, "%s %u %s %u\n", saddr_buf, (unsigned)udph->source, daddr_buf, (unsigned)udph->dest);
		}
	}
	return 0;
}

#if defined(_WIN32) || defined(_WIN64)
/*
	get local MAC adress and router MAC
*/
static int pcap_get_mac(uint8_t* dmac, uint8_t* smac) {
	char *dev, errbuf[PCAP_ERRBUF_SIZE];
	int res;
	conn_addr_t local_addr;
	pcap_t *pcap_handle;
	int pkt_readed = 0;
	struct bpf_program filter;

	dev = pcap_lookupdev(errbuf);
	if (dev == NULL)
		return -1;

	pcap_handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
	if (pcap_handle == NULL)
		return -1;

	if (pcap_compile(pcap_handle, &filter, "port 53", 1, 0)) {
		pcap_close(pcap_handle);
		return -1;
	}

	if (pcap_setfilter(pcap_handle, &filter)) {
		pcap_close(pcap_handle);
		return -1;
	}

	while (1) {
		struct pcap_pkthdr* hdr;
		const u_char* pkt;

		if ((pkt_readed % 14) == 0) {
			int fd = tcp_connect("8.8.8.8", 53);
			if (fd != -1) {
				socklen_t addr_len = sizeof(conn_addr_t);
				getsockname(fd, (struct sockaddr*)&local_addr.addr4, &addr_len);
				closesocket(fd);
			}
		}

		pkt_readed++;
		int res = pcap_next_ex(pcap_handle, &hdr, &pkt);
		if (res != 1) 
			continue;
		if (hdr->caplen < (sizeof(ethheader_t) + sizeof(ipheader_t)))
			continue;

		ethheader_t* eth = (ethheader_t*)pkt;
		if (eth->type != ETH_TYPE_IP)
			continue;
		ipheader_t* ip = (ipheader_t*)(pkt + sizeof(ethheader_t));

		if (ip->daddr == 0x08080808) {
			memcpy(dmac, eth->dmac, sizeof(eth->dmac));
			memcpy(smac, eth->smac, sizeof(eth->smac));
			break;
		} else if (ip->saddr == 0x08080808) {
			memcpy(dmac, eth->smac, sizeof(eth->smac));
			memcpy(smac, eth->dmac, sizeof(eth->dmac));
			break;
		}
	}

	pcap_close(pcap_handle);

	return 0;
}
#endif

static int scan() {
	//https://stackoverflow.com/questions/70861113/port-scan-written-in-c-with-proxy-support

		//In linux
#if !defined(_WIN32) && !defined(_WIN64)

	int rsck;
	int i;
	uint16_t source_port;
	char scanner_rawpkt[sizeof(struct iphdr) + sizeof(struct tcphdr)] = { 0 };
	struct iphdr *iph;
	struct tcphdr *tcph;
	conn_addr_t local_addr;

	rand_init();

	if ((rsck = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) == -1) {
		fprintf(stderr, "Error: socket() == -1 (Maybe not have administrative or root rights)\n");
		return -1;
	}

	fcntl(rsck, F_SETFL, O_NONBLOCK | fcntl(rsck, F_GETFL, 0));
	i = 1;
	if (setsockopt(rsck, IPPROTO_IP, IP_HDRINCL, (char*)&i, sizeof(i)) != 0) {
		fprintf(stderr, "Error: setsockopt() != 0\n");
		close(rsck);
		return -1;
	}
	if (!get_local_ip_adress(&local_addr) || (local_addr.addr4.sin_family != AF_INET)) {
		fprintf(stderr, "Error: not get local address. Check internet connection\n");
		close(rsck);
		return -1;
	}

	uint32_t LOCAL_ADDR = local_addr.addr4.sin_addr.s_addr;

	do {
		source_port = rand_next() & 0xffff;
	} while (source_port < 1024);


	iph = (struct iphdr *)scanner_rawpkt;
	tcph = (struct tcphdr *)(iph + 1);

	// Set up IPv4 header
	iph->ihl = 5;
	iph->version = 4;
	iph->tot_len = htons(sizeof(struct iphdr) + sizeof(struct tcphdr));
	iph->id = rand_next();
	iph->ttl = 64;
	iph->protocol = IPPROTO_TCP;

	// Set up TCP header
	tcph->dest = htons(23);
	tcph->source = htons(source_port);
	tcph->doff = 5;
	tcph->window = rand_next() & 0xffff;
	tcph->syn = 1;



	while (true) {
		for (i = 0; i < 160; i++) {
			uint32_t dest_addr = get_random_ip();

			for (int j = 0; j < scan_ports_count; j++) {
				for (int k = scan_ports[j]->start_range; k <= scan_ports[j]->end_range; k++) {

					struct sockaddr_in paddr = { 0 };
					struct iphdr *iph = (struct iphdr *)scanner_rawpkt;
					struct tcphdr *tcph = (struct tcphdr *)(iph + 1);

					iph->id = rand_next();
					iph->saddr = LOCAL_ADDR;
					iph->daddr = dest_addr;
					iph->check = 0;
					iph->check = checksum_generic((uint16_t *)iph, sizeof(struct iphdr));


					tcph->dest = htons(k);
					tcph->seq = iph->daddr;
					tcph->check = 0;
					tcph->check = checksum_tcpudp(iph, tcph, htons(sizeof(struct tcphdr)), sizeof(struct tcphdr));

					paddr.sin_family = AF_INET;
					paddr.sin_addr.s_addr = iph->daddr;
					paddr.sin_port = tcph->dest;

					errno = 0;
					if (sendto(rsck, scanner_rawpkt, sizeof(scanner_rawpkt), MSG_NOSIGNAL, (sockaddr*)&paddr, sizeof(paddr)) <= 0) {
						if (errno == EAGAIN || errno == EWOULDBLOCK || sock_is_would_block()) {
							break;
						}
					}
					sleep_millisec(scan_wait_each_send_to);
				}
			}


		}

		while (true) {
			int n;
			char dgram[1514];
			struct iphdr *iph = (struct iphdr *)dgram;
			struct tcphdr *tcph = (struct tcphdr *)(iph + 1);

			errno = 0;
			n = recvfrom(rsck, dgram, sizeof(dgram), MSG_NOSIGNAL, NULL, NULL);
			if (n <= 0 || errno == EAGAIN || errno == EWOULDBLOCK || sock_is_would_block())
				break;
			if (n < (sizeof(ipheader_t) + sizeof(tcpheader_t)))
				continue;

			if (iph->daddr != LOCAL_ADDR)
				continue;
			if (iph->protocol != IPPROTO_TCP)
				continue;
			uint16_t src_port = htons(tcph->source);
			prt_rng *prt_rng = NULL;
			for (int j = 0; j < scan_ports_count; j++) {
				if (scan_ports[j]->is_tcp && (scan_ports[j]->start_range <= src_port) && (src_port <= scan_ports[j]->end_range)) {
					prt_rng = scan_ports[j];
					break;
				}
			}

			if (prt_rng == NULL)
				continue;
			if (tcph->dest != htons(source_port))
				continue;
			if (!tcph->syn)
				continue;
			if (!tcph->ack)
				continue;
			if (tcph->rst)
				continue;
			if (tcph->fin)
				continue;
			if (htonl(ntohl(tcph->ack_seq) - 1) != iph->saddr)
				continue;

			locked_printf(
				stdout, 
				"%u.%u.%u.%u %u %u.%u.%u.%u %u\r\n",
				(unsigned)((uint8_t*)&iph->saddr)[0],
				(unsigned)((uint8_t*)&iph->saddr)[1],
				(unsigned)((uint8_t*)&iph->saddr)[2],
				(unsigned)((uint8_t*)&iph->saddr)[3],
				(unsigned)htons(tcph->source), //Source port

				(unsigned)((uint8_t*)&iph->daddr)[0],
				(unsigned)((uint8_t*)&iph->daddr)[1],
				(unsigned)((uint8_t*)&iph->daddr)[2],
				(unsigned)((uint8_t*)&iph->daddr)[3],
				(unsigned)htons(tcph->dest)  //Dest port
			);
		}
		sleep_millisec(scan_wait_time); //wait scan_wait_time milliseconds
	}
	return 0;
#else
	//https://github.com/fluby0/tcp-block/blob/d7609647664d82fe6f81523aec02cefa2f4226da/tcp-block.c#L64

	int i, count_readed;
	uint16_t source_port;
	char scanner_rawpkt[sizeof(ethheader_t) + sizeof(ipheader_t) + sizeof(tcpheader_t)] = { 0 };
	ipheader_t *iph;
	tcpheader_t *tcph;
	ethheader_t*eth;
	conn_addr_t local_addr;
	uint8_t dmac[6], smac[6];
	rand_init();

	char *dev, errbuf[PCAP_ERRBUF_SIZE];
	pcap_t *pcap_handle;
	struct bpf_program filter;
	uint8_t* pkt_buf;

	errbuf[0] = '\0';

	if (pcap_get_mac(dmac, smac) != 0) {
		return -1;
	}
	dev = pcap_lookupdev(errbuf);
	if (dev == NULL) {
		locked_printf(stderr, "\nError: pcap_lookupdev() == NULL (Maybe not have administrative or root rights) (%s)\n", errbuf);
		return -1;
	}

	pcap_handle = pcap_open_live(dev, BUFSIZ, 1, 1, errbuf);
	if (pcap_handle == NULL) {
		locked_printf(stderr, "\nError: pcap_open_live() == NULL (Maybe not have administrative or root rights) (%s)\n", errbuf);
		return -1;
	}

	if (pcap_compile(pcap_handle, &filter, "ip", 1, 0)) {
		locked_printf(stderr, "\nError: pcap_compile() != 0\n");
		pcap_close(pcap_handle);
		return -1;
	}

	if (pcap_setfilter(pcap_handle, &filter)) {
		locked_printf(stderr, "\nError: pcap_setfilter() != 0\n");
		pcap_close(pcap_handle);
		return -1;
	}

	if (!get_local_ip_adress(&local_addr) || (local_addr.addr4.sin_family != AF_INET)) {
		locked_printf(stderr, "Error: not get local address. Check internet connection\n");
		pcap_close(pcap_handle);
		return -1;
	}

	uint32_t LOCAL_ADDR = local_addr.addr4.sin_addr.s_addr;

	do {
		source_port = rand_next() & 0xffff;
	} while (source_port < 1024);

	eth = (ethheader_t *)scanner_rawpkt;
	iph = (ipheader_t *)(eth + 1);
	tcph = (tcpheader_t *)(iph + 1);

	memcpy(eth->dmac, dmac, sizeof(dmac));
	memcpy(eth->smac, smac, sizeof(smac));
	eth->type = ETH_TYPE_IP;

	// Set up IPv4 header
	iph->ihl = 5;
	iph->version = 4;
	iph->len = sizeof(ipheader_t) + sizeof(tcpheader_t);
	iph->id = rand_next();
	iph->ttl = 64;
	iph->protocol = IPPROTO_TCP;

	// Set up TCP header
	tcph->dest = 23;
	tcph->source = source_port;
	tcph->thl = 5;
	tcph->window = rand_next() & 0xffff;
	tcph->syn = 1;
#pragma pack(push, 1)
	typedef struct pseudoipheader_t {
		uint32_t saddr;
		uint32_t daddr;
		uint8_t reserved;
		uint8_t protocol;
		uint16_t tcp_len;
	} pseudoheader_t;
#pragma pack(pop)

	while (true) {
		for (i = 0; i < 160; i++) {
			uint32_t dest_addr = get_random_ip();
			//uint32_t dest_addr = 0x5601A8C0;//0xC0A801D7;
			for (int j = 0; j < scan_ports_count; j++) {
				for (int k = scan_ports[j]->start_range; k <= scan_ports[j]->end_range; k++) {
					ethheader_t* eth = (ethheader_t *)scanner_rawpkt;
					ipheader_t* iph = (ipheader_t *)(eth + 1);
					tcpheader_t* tcph = (tcpheader_t *)(iph + 1);

					*((uint16_t*)&iph->id) = rand_next();
					*((uint32_t*)&iph->saddr) = LOCAL_ADDR;
					*((uint32_t*)&iph->daddr) = dest_addr;
					iph->check = 0;
					*((uint16_t*)&iph->check) = checksum_generic((uint16_t *)iph, sizeof(ipheader_t));


					tcph->dest = k;
					tcph->seq = iph->daddr;
					tcph->check = 0;

					pseudoipheader_t pseudo;
					uint8_t cksum[sizeof(pseudoipheader_t) + sizeof(tcpheader_t)];

					pseudo.saddr = *((uint32_t*)&iph->saddr);
					pseudo.daddr = *((uint32_t*)&iph->daddr);
					pseudo.reserved = 0;
					pseudo.protocol = IPPROTO_TCP;
					pseudo.tcp_len = htons(sizeof(tcpheader_t));
					
					

					memcpy(cksum, &pseudo, sizeof(pseudoipheader_t));
					memcpy(cksum + sizeof(pseudoipheader_t), tcph, sizeof(tcpheader_t));
					*((uint16_t*)&tcph->check) = checksum_generic((uint16_t *)cksum, sizeof(cksum));

					int res = pcap_sendpacket(pcap_handle, (u_char*)eth, sizeof(ethheader_t) + sizeof(ipheader_t) + sizeof(tcpheader_t));
					if (res != 0)
						i = 160;
					
					sleep_millisec(scan_wait_each_send_to);
				}
			}


		}
		count_readed = 0;
		while (true) {
			struct pcap_pkthdr* hdr;
			const u_char* pkt;
			
			if (count_readed > 100)
				break;
			count_readed++;
			int res = pcap_next_ex(pcap_handle, &hdr, &pkt);
			if (res != 1)
				continue;
			if (hdr->caplen < (sizeof(ipheader_t) + sizeof(tcpheader_t) + sizeof(ethheader_t)))
				continue;

			ethheader_t* eth = (ethheader_t *)pkt;

			if (eth->type != ETH_TYPE_IP)
				continue;

			ipheader_t* iph = (ipheader_t *)(eth + 1);
			tcpheader_t* tcph = (tcpheader_t *)(iph + 1);

			if (*((uint32_t*)&iph->daddr) != LOCAL_ADDR)
				continue;
			if (iph->protocol != IPPROTO_TCP)
				continue;
			uint16_t src_port = tcph->source;
			prt_rng *prt_rng = NULL;
			for (int j = 0; j < scan_ports_count; j++) {
				if (scan_ports[j]->is_tcp && (scan_ports[j]->start_range <= src_port) && (src_port <= scan_ports[j]->end_range)) {
					prt_rng = scan_ports[j];
					break;
				}
			}

			if (prt_rng == NULL)
				continue;
			if (tcph->dest != source_port)
				continue;
			if (!tcph->syn)
				continue;
			if (!tcph->ack)
				continue;
			if (tcph->rst)
				continue;
			if (tcph->fin)
				continue;
			if ((tcph->ack_seq - 1) != iph->saddr)
				continue;

			locked_printf(
				stdout, 
				"%u.%u.%u.%u %u %u.%u.%u.%u %u\r\n",
				(unsigned)((uint8_t*)&iph->saddr)[0],
				(unsigned)((uint8_t*)&iph->saddr)[1],
				(unsigned)((uint8_t*)&iph->saddr)[2],
				(unsigned)((uint8_t*)&iph->saddr)[3],
				(unsigned)tcph->source, //Source port

				(unsigned)((uint8_t*)&iph->daddr)[0],
				(unsigned)((uint8_t*)&iph->daddr)[1],
				(unsigned)((uint8_t*)&iph->daddr)[2],
				(unsigned)((uint8_t*)&iph->daddr)[3],
				(unsigned)tcph->dest  //Dest port
			);
		}
		sleep_millisec(scan_wait_time); //wait scan_wait_time milliseconds
	}
	return 0;
#endif

}


static void start_scan(void*) {
	scan();
}

static void start_sniff_ip4(void*) {
	sniff(false);
}

static void start_sniff_ip6(void*) {
	sniff(true);
}

int main(int argc, char* argv[]) {
	__utils_init();
	if (argc <= 1) {
	lblHelp:
		printf(
			"Usage: <program name> [option1 ... option n]\n"
			"Scan ports and sniff traffic.\n"
			" Options:\n"
			" -a <ip address> target ip address\n"
			" -ip4 is sniff ipv4 (enabled by default)\n"
			" -ip6 is sniff ipv6\n"
			" -psc <start port>-<end port> or -psc <port> target Port SCan\n"
			" -psn <start port>-<end port> or -psn <port> target Port SNiffing\n"
			" -r Run as raw packet sniffer\n"
			" -q Run as global network scanner (send SYN pakets and sniff)\n"
			" -s Recive only SYN packets\n"
			" -u Recive pakets from any address\n"
			" -w <wait time> Wait scan ports or glob inet (in milliseconds) (default 3000 millisec)(for globscan 400)\n"
			" -i <wait time> Wait when sends SYN pakets(used with -q flag)\n"
			" -h Show this help\n"
		);
		return 1;
	}
	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-psc") == 0) {
			i++;
			if (i >= argc) {
				locked_printf(stderr, "Invalid argument (scan port range)\n");
				goto lblHelp;
			}
			scan_ports = (prt_rng**)realloc(scan_ports, sizeof(scan_ports[0]) * (scan_ports_count + 2));
			scan_ports[scan_ports_count] = (prt_rng*)malloc(sizeof(prt_rng));
			scan_ports[scan_ports_count]->start_range = atoi(argv[i]);
			char* a = strstr(argv[i], "-");
			if (a != NULL) {
				scan_ports[scan_ports_count]->end_range = atoi(a + 1);
				scan_ports[scan_ports_count]->is_only_start_range = false;
				if (scan_ports[scan_ports_count]->start_range > scan_ports[scan_ports_count]->end_range) {
					locked_printf(
						stderr,
						"Invalid argument (scan port range) %u-%u\n",
						(unsigned)scan_ports[scan_ports_count]->start_range,
						(unsigned)scan_ports[scan_ports_count]->end_range
					);
					goto lblHelp;
				}
			} else {
				scan_ports[scan_ports_count]->is_only_start_range = true;
				scan_ports[scan_ports_count]->end_range = scan_ports[scan_ports_count]->start_range;
			}
			scan_ports[scan_ports_count]->is_tcp = true;
			scan_ports[scan_ports_count]->is_udp = false;
			scan_ports_count++;
		} else if (strcmp(argv[i], "-psn") == 0) {
			i++;
			if (i >= argc) {
				locked_printf(stderr, "Invalid argument (sniff port range)\n");
				goto lblHelp;
			}
			sniff_ports = (prt_rng**)realloc(sniff_ports, sizeof(sniff_ports[0]) * (sniff_ports_count + 2));
			sniff_ports[sniff_ports_count] = (prt_rng*)malloc(sizeof(prt_rng));
			sniff_ports[sniff_ports_count]->start_range = atoi(argv[i]);
			char* a = strstr(argv[i], "-");
			if (a != NULL) {
				sniff_ports[sniff_ports_count]->end_range = atoi(a + 1);
				sniff_ports[sniff_ports_count]->is_only_start_range = false;
				if (sniff_ports[sniff_ports_count]->start_range > sniff_ports[sniff_ports_count]->end_range) {
					locked_printf(
						stderr,
						"Invalid argument (sniff port range) %u-%u\n",
						(unsigned)sniff_ports[sniff_ports_count]->start_range,
						(unsigned)sniff_ports[sniff_ports_count]->end_range
					);
					goto lblHelp;
				}
			} else {
				sniff_ports[sniff_ports_count]->is_only_start_range = true;
				sniff_ports[sniff_ports_count]->end_range = sniff_ports[sniff_ports_count]->start_range;
			}
			sniff_ports[sniff_ports_count]->is_tcp = true;
			sniff_ports[sniff_ports_count]->is_udp = false;
			sniff_ports_count++;
		} else if (strcmp(argv[i], "-a") == 0) {
			i++;
			if (i >= argc) {
				locked_printf(stderr, "Invalid argument (ip address)\n");
				goto lblHelp;
			}
			IpAdresses = (ip_host_addr**)realloc(IpAdresses, sizeof(IpAdresses[0]) * (CountAdresses + 2));
			IpAdresses[CountAdresses] = (ip_host_addr*)malloc(sizeof(ip_host_addr));
			IpAdresses[CountAdresses]->str = argv[i];
			str_to_sockaddr(argv[i], &IpAdresses[CountAdresses]->addr);

			CountAdresses++;
		} else if (strcmp(argv[i], "-ip4") == 0) {
			is_sniff_ipv4 = 1;
		} else if (strcmp(argv[i], "-ip6") == 0) {
			is_sniff_ipv6 = 1;
		} else if (strcmp(argv[i], "-r") == 0) {
			is_sniff_raw = 1;
		} else if (strcmp(argv[i], "-s") == 0) {
			is_only_syn_paket = 1;
		} else if(strcmp(argv[i], "-h") == 0){
			goto lblHelp;
		} else if (strcmp(argv[i], "-u") == 0) {
			is_recieve_from_any_address = 1;
		}else if (strcmp(argv[i], "-q") == 0) {
			is_scan_global_net = 1;
		} else if (strcmp(argv[i], "-w") == 0) {
			i++;
			if (i >= argc) {
				locked_printf(stderr, "Invalid argument\n");
				goto lblHelp;
			}
			sscanf(argv[i], "%i", &wait_connect);
			sscanf(argv[i], "%i", &scan_wait_time);
		} else if (strcmp(argv[i], "-i") == 0) {
			i++;
			if (i >= argc) {
				locked_printf(stderr, "Invalid argument\n");
				goto lblHelp;
			}
			sscanf(argv[i], "%i", &scan_wait_each_send_to);
		} else {
			locked_printf(stderr, "Invalid argument\n");
			goto lblHelp;
		}
	}
	if (is_sniff_raw) {
		if (is_sniff_ipv4 == 0 && is_sniff_ipv6 == 0) {
			thread_create(start_sniff_ip4, NULL);
		} else {
			if (is_sniff_ipv4)
				thread_create(start_sniff_ip4, NULL);
			if (is_sniff_ipv6)
				thread_create(start_sniff_ip6, NULL);
		}
	}
	if (is_scan_global_net) {
		thread_create(start_scan, NULL);
	}
	if (is_sniff_raw || is_scan_global_net) {
		while (1) {
			sleep_millisec(0x00ffffff);
		}
	}

	if (CountAdresses <= 0) {
		locked_printf(stderr, "Error not have target ip address (-a <ip>)\n");
		goto lblHelp;
	}

	//////////////////////////
	//pollfd
	int common_count_scan_ports = 0;
	for (int i = 0; i < scan_ports_count; i++) {
		if (scan_ports[i]->is_only_start_range) {
			common_count_scan_ports++;
		} else {
			common_count_scan_ports += ((scan_ports[i]->end_range - scan_ports[i]->start_range) + 1);
		}
	}
	
	pollfd* PollFd = (pollfd*)malloc(common_count_scan_ports * sizeof(pollfd));
	int* PollPorts = (int*)malloc(common_count_scan_ports * sizeof(int));
	int Fd;
	int PollFdIndex = 0;
	int Res;
	conn_addr_t addr;

	for (int i = 0; i < scan_ports_count;i++) {
		
		for (int j = scan_ports[i]->start_range; j <= scan_ports[i]->end_range; j++) {

			if ((Fd = socket(IpAdresses[0]->addr.addr4.sin_family, SOCK_STREAM, IPPROTO_TCP)) == -1)
				continue;
			sock_switch_non_block(Fd, 1);

			if (IpAdresses[0]->addr.addr4.sin_family == AF_INET) {
				IpAdresses[0]->addr.addr4.sin_port = htons(j);
			} else if (IpAdresses[0]->addr.addr4.sin_family == AF_INET6) {
				IpAdresses[0]->addr.addr6.sin6_port = htons(j);
			}
			
			if ((Res = connect(Fd, (sockaddr*)&IpAdresses[0]->addr, sizeof(IpAdresses[0]->addr))) == 0) {
				locked_printf(stdout, "%i ", j);
				closesocket(Fd);
				continue;
			} else if (sock_is_would_block()) {
				PollFd[PollFdIndex].fd = Fd;
				PollFd[PollFdIndex].events = POLLIN | POLLOUT;
				PollFd[PollFdIndex].revents = 0;
				PollPorts[PollFdIndex] = j;
				PollFdIndex++;
			} else {
				closesocket(Fd);
				continue;
			}
		}
	}
	
	while (true) {
		if (PollFdIndex <= 0)
			break;
		long long StartWaitTime = time_millisec();
		int PollRes = poll(PollFd, PollFdIndex, wait_connect);
		if (PollRes < 0) {
			return 1;
		}

		long long EndWaitTime = time_millisec();
		int Waited = EndWaitTime - StartWaitTime;
		if (Waited < 0)
			Waited = 0;
		wait_connect -= Waited;

		for (int i = 0; i < PollFdIndex; i++) {
			if (PollFd[i].revents & (POLLERR | POLLHUP)) {
				if (PollFdIndex > 0) {
					memcpy(&(PollFd[i]), &(PollFd[PollFdIndex - 1]), sizeof(PollFd[0]));
					PollPorts[i] = PollPorts[PollFdIndex - 1];
					PollFdIndex--;
				}
			}else if (PollFd[i].revents & (POLLIN | POLLOUT)) {
				locked_printf(stdout, "%i ", PollPorts[i]);
				if (PollFdIndex > 0) {
					memcpy(&(PollFd[i]), &(PollFd[PollFdIndex - 1]), sizeof(PollFd[0]));
					PollPorts[i] = PollPorts[PollFdIndex - 1];
					PollFdIndex--;
				}
			} 
			PollFd[i].revents = 0;
		}
		if (wait_connect <= 0)
			break;
	}
	return 0;
}



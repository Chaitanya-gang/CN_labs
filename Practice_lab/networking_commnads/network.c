Practical 20: Networking Commands in Linux (Q1)
Aim: Study and execute important networking commands used for network configuration, monitoring, troubleshooting, packet analysis, remote access and security.

This practical is different from the previous ones: these are Linux terminal commands, not C socket programs. You don't need separate client and server code.

We'll cover all eight commands from your practical list.
1. traceroute — Trace the route
Purpose: Displays the path taken by packets from your computer to a destination.
traceroute google.com


If the command is not installed:
sudo apt install traceroute


Example output:
traceroute to google.com
1  192.168.1.1
2  10.10.0.1
3  * * *
4  ...


Understand:
- Each numbered line represents a hop.
- A hop is generally a router through which the packet passes.
- * * * means no response was received before the timeout; it does not necessarily mean the network is broken.
Alternative:
tracepath google.com


Viva: What is traceroute?

It is a network diagnostic tool used to identify the route and intermediate routers between source and destination.
2. mtr — My Traceroute
Purpose: Combines traceroute and ping to continuously monitor network performance and packet loss at each hop.

Install:
sudo apt install mtr


Run:
mtr google.com


For a report:
mtr -r -c 10 google.com


Example output:
HOST: linux
Loss%  Snt  Last  Avg  Best  Wrst
 0.0%   10   2.1  2.5   1.8   4.0
10.0%   10   5.2  6.0   4.0   9.0


Important fields:
Field	Meaning
Loss%	Packet loss percentage
Snt	Packets sent
Last	Latest response time
Avg	Average response time
Best	Minimum response time
Wrst	Maximum response time

Viva: Difference between traceroute and MTR?

Traceroute traces the route, whereas MTR continuously monitors route and packet-loss statistics.
3. iftop — Network bandwidth monitoring
Purpose: Displays real-time network bandwidth usage by connections.

Install:
sudo apt install iftop


Find your interface:
ip -br link


Run:
sudo iftop -i eth0


Replace eth0 with your actual interface, such as wlan0.








linuxtechi.com


Important:
- Shows source and destination connections.
- Displays transmission and reception rates.
- Helps identify bandwidth-heavy connections.
Viva: What is bandwidth?

The maximum capacity of a communication channel to transfer data per unit time.
4. netstat — Network statistics
Purpose: Displays network connections, routing tables, listening ports and network statistics.

Install:
sudo apt install net-tools


Important commands:

Display all connections:
netstat -a


Display listening ports:
netstat -l


Display TCP connections:
netstat -t


Display UDP connections:
netstat -u


Display process IDs and names:
sudo netstat -tulnp


Example:
Proto  Local Address      State
tcp    0.0.0.0:8080       LISTEN
tcp    127.0.0.1:22       LISTEN


Here, port 8080 is listening for incoming TCP connections.

Modern alternative:
ss -tulnp


Viva: What is a listening port?

A port on which an application waits for incoming network connections or datagrams.
5. tcpdump — Packet capturing
Purpose: Captures and analyzes network packets from a selected interface.

Install:
sudo apt install tcpdump


Capture packets:
sudo tcpdump -i any


Capture only TCP packets:
sudo tcpdump -i any tcp


Capture only UDP packets:
sudo tcpdump -i any udp


Capture packets on port 8080:
sudo tcpdump -i any port 8080


Save packets to a file:
sudo tcpdump -i any -w capture.pcap


Read saved packets:
tcpdump -r capture.pcap










snapcraft.io


Try this with our previous practical:
1. Open terminal 1.
2. Run sudo tcpdump -i lo port 8080.
3. Start your TCP client-server program in another terminal.
4. Observe the captured packets.
Viva: What is tcpdump?

A command-line packet analyzer used to capture and inspect network traffic.
6. ssh — Secure Shell
Purpose: Provides secure remote access to another computer over a network.

Syntax:
ssh username@IP_ADDRESS


Example:
ssh student@192.168.1.10


To install the SSH server:
sudo apt install openssh-server


Start the service:
sudo systemctl start ssh


Check status:
sudo systemctl status ssh


Copy a file remotely:
scp file.txt student@192.168.1.10:/home/student/


Viva: Why is SSH secure?

It encrypts communication between the client and server, helping protect credentials and transmitted data.
7. nmap — Network scanning
Purpose: Discovers hosts, services and open ports on a network.

Install:
sudo apt install nmap


Scan your own computer:
nmap 127.0.0.1


Scan a specific port:
nmap -p 8080 127.0.0.1


Detect service versions:
nmap -sV 127.0.0.1


Example output:
PORT     STATE SERVICE
22/tcp   open  ssh
8080/tcp open  http-proxy


Port states:
State	Meaning
Open	Application is accepting connections
Closed	Host responds, but no application listens there
Filtered	A firewall or other filtering prevents Nmap from determining the state

Viva: What is port scanning?

Checking network ports to identify which services are available on a host.

Only scan systems and networks you own or have explicit permission to test.
8. iptables / nftables — Firewall configuration
Purpose: Controls incoming, outgoing and forwarded network traffic using firewall rules.
A. iptables
Display firewall rules:
sudo iptables -L -n -v


Allow incoming TCP traffic on port 8080:
sudo iptables -A INPUT -p tcp --dport 8080 -j ACCEPT


Block incoming traffic on port 9090:
sudo iptables -A INPUT -p tcp --dport 9090 -j DROP


Delete a rule:
sudo iptables -D INPUT -p tcp --dport 9090 -j DROP


B. nftables
Display rules:
sudo nft list ruleset


nftables is the modern Linux packet-filtering framework and is generally preferred for new firewall configurations.

Caution: Firewall changes can disrupt network access. Don't flush existing rules or change remote firewall policies on a system you depend on without a recovery plan.

Viva: What is a firewall?

A security system that filters network traffic according to predefined rules.

9. Quick revision table
Command	Main purpose
traceroute	Find packet route
mtr	Monitor route and packet loss
iftop	Monitor bandwidth
netstat	Display connections and ports
tcpdump	Capture packets
ssh	Secure remote login
nmap	Discover hosts and open ports
iptables	Configure firewall rules
nftables	Modern firewall framework
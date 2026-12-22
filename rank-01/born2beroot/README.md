*This project has been created as part of the 42 curriculum by jhimmero.*

## Description
A System Administration project focused on virtualization, setting up a secure Debian server with strict password policies, sudo configurations, firewalls, and custom monitoring.

## Technical Choices & Comparisons

### Debian vs Rocky Linux
* **Debian:** Extremely stable, massive community support, and straightforward package management via APT, making it ideal for learning system administration.
* **Rocky Linux:** An enterprise-focused RHEL downstream copy. It is more complex to set up (requires configuring SELinux and firewalld) and less beginner-friendly.

### AppArmor vs SELinux
* **AppArmor:** Debian's default security module. It uses path-based access control, which is easier to read and configure for specific applications.
* **SELinux:** Rocky's default module. It uses complex security labels and policies, offering deeper control but with a significantly higher configuration overhead.

### UFW vs firewalld
* **UFW (Uncomplicated Firewall):** A lightweight interface for iptables. Perfect for allowing specific ports (like 4242) with simple syntax.
* **firewalld:** A zone-based firewall daemon used in Rocky. More powerful for dynamic network zones but overkill for a single-port server.

### VirtualBox vs UTM
* **UTM:** Natively supports Apple Silicon (M2 architecture) using Apple's Virtualization framework, offering near-native performance on macOS.
* **VirtualBox:** The industry standard for Intel/AMD chips, but poorly optimized or unsupported on ARM-based Apple Silicon.

## Instructions
To run the server and connect via SSH from the host machine:
ssh jhimmero@YOUR_VM_IP -p 4242

## Resources
* Debian Official Documentation (https://www.debian.org/doc/)
* Sudoers Manual & Policy Configuration
* AI Usage Disclaimer: AI tools were used during this project to understand system administration concepts, debug configuration syntax for PAM/Sudoers, and assist in structuring the shell script variables. No direct code shortcuts were taken without architectural comprehension.

## VM Technical Specifications
* **Hostname:** jhimmero42
* **SSH Port:** 4242 (UFW configured and active)
* **OS:** Debian 12 (ARM64 via UTM)
* **Sudo Configuration:** Strict paths, TTY required, custom log path at `/var/log/sudo/sudo_config`
* **Password Policy:** Minimum 10 characters, mixed case, numeric, expire every 30 days, 7 days warning, historical limit of 7.

## LVM Partitioning
* `/` (root)
* `/home`
* `/var`
* `/var/log`
* `/srv`
* `/tmp`
* `swap`

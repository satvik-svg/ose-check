# Practical 1: Basics of Operating Systems and Linux Commands

## Display current Date & Time

### Command:
```bash
date
```

### Detailed Format:
```bash
date "+%d-%m-%Y %H:%M:%S"
```

### Example Output:
```
Wed Dec 31 14:30:45 IST 2025
```

---

## Display current working directory

### Command:
```bash
pwd
```

### Example Output:
```
/home/username/documents
```

---

## List files in the current directory

### Basic Listing:
```bash
ls
```

### Detailed Listing:
```bash
ls -l
```

### List all files (including hidden):
```bash
ls -la
```

### List with human-readable sizes:
```bash
ls -lh
```

### Example Output:
```
total 32
drwxr-xr-x  2 user user 4096 Dec 31 14:30 folder1
-rw-r--r--  1 user user 1234 Dec 31 14:25 file1.txt
-rw-r--r--  1 user user 5678 Dec 31 14:20 file2.txt
```

---

## Give reading and writing permission to a specific file to all groups

### Change file permissions to read and write for all:
```bash
chmod 666 filename.txt
```

### Breakdown:
- **6** (Owner): Read (4) + Write (2) = 6
- **6** (Group): Read (4) + Write (2) = 6
- **6** (Others): Read (4) + Write (2) = 6

### Alternative symbolic notation:
```bash
chmod a+rw filename.txt
```

### Give read, write, execute to all:
```bash
chmod 777 filename.txt
```

### Check permissions:
```bash
ls -l filename.txt
```

### Example Output:
```
-rw-rw-rw- 1 user user 1234 Dec 31 14:30 filename.txt
```

---

## Additional Useful Linux Commands

### File Operations:
```bash
# Create a file
touch filename.txt

# Copy file
cp source.txt destination.txt

# Move/Rename file
mv oldname.txt newname.txt

# Delete file
rm filename.txt

# View file content
cat filename.txt

# View file with pagination
less filename.txt
more filename.txt

# View first 10 lines
head filename.txt

# View last 10 lines
tail filename.txt
```

### Directory Operations:
```bash
# Create directory
mkdir dirname

# Create nested directories
mkdir -p parent/child/grandchild

# Remove empty directory
rmdir dirname

# Remove directory with contents
rm -r dirname

# Change directory
cd /path/to/directory

# Go to home directory
cd ~

# Go to previous directory
cd -
```

### System Information:
```bash
# Display system information
uname -a

# Display kernel version
uname -r

# Display hostname
hostname

# Display current user
whoami

# Display logged in users
who

# Display system uptime
uptime

# Display memory usage
free -h

# Display disk usage
df -h

# Display directory size
du -sh directory_name
```

### Process Management:
```bash
# List all processes
ps aux

# Display process tree
pstree

# Kill a process
kill PID
kill -9 PID  # Force kill

# Find process by name
pgrep process_name

# Kill process by name
pkill process_name

# Display real-time process information
top
htop  # If installed
```

### File Searching:
```bash
# Find file by name
find /path -name "filename"

# Find file by type
find /path -type f  # Files
find /path -type d  # Directories

# Search content in files
grep "pattern" filename.txt
grep -r "pattern" /path/  # Recursive search
```

### File Permissions:
```bash
# Change owner
chown user:group filename

# Change group
chgrp groupname filename

# Set special permissions
chmod u+x script.sh  # Add execute for user
chmod g-w file.txt   # Remove write for group
chmod o+r file.txt   # Add read for others
```

### Network Commands:
```bash
# Display network interfaces
ifconfig
ip addr

# Ping a host
ping google.com

# Display network connections
netstat -tulpn

# Download file
wget URL
curl -O URL

# Test DNS
nslookup domain.com
dig domain.com
```

### Compression & Archives:
```bash
# Create tar archive
tar -cvf archive.tar files/

# Extract tar archive
tar -xvf archive.tar

# Create compressed archive
tar -czvf archive.tar.gz files/

# Extract compressed archive
tar -xzvf archive.tar.gz

# Zip files
zip archive.zip file1 file2

# Unzip files
unzip archive.zip
```

---

## Exit Command

```bash
exit
```

Or press `Ctrl + D`

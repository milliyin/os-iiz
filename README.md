# os-iiz
os demo in c 



# Build the image
docker build -t ubuntu-os-iiz:v1 .

# Run the container with SSH port mapped
docker run -d -p 2222:22 --name my-os-container ubuntu-os-iiz:v1

# Connect via SSH
ssh root@localhost -p 2222
# Password: password
```

## Connect with VS Code

1. Install "Remote - SSH" extension in VS Code
2. Add to SSH config (~/.ssh/config):
```
Host my-container
    HostName localhost
    User root
    Port 2222

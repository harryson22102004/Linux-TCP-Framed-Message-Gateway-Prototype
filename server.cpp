#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

static bool read_full(int fd, void* data, std::size_t n) {
  auto* p=static_cast<char*>(data); std::size_t done=0;
  while(done<n) { auto r=::recv(fd,p+done,n-done,0); if(r==0) return false; if(r<0) { if(errno==EINTR) continue; return false; } done+=static_cast<std::size_t>(r); }
  return true;
}
static bool write_full(int fd,const void* data,std::size_t n) {
  auto* p=static_cast<const char*>(data); std::size_t done=0;
  while(done<n) { auto r=::send(fd,p+done,n-done,MSG_NOSIGNAL); if(r<0) { if(errno==EINTR) continue; return false; } done+=static_cast<std::size_t>(r); }
  return true;
}
static void serve_client(int fd) {
  while(true) {
    std::uint32_t net_len;
    if(!read_full(fd,&net_len,sizeof(net_len))) break;
    std::uint32_t len=ntohl(net_len);
    if(len==0 || len>65536) break;
    std::vector<char> payload(len);
    if(!read_full(fd,payload.data(),payload.size())) break;
    std::uint32_t response_len=htonl(len+1);
    char status=0;
    if(!write_full(fd,&response_len,sizeof(response_len)) || !write_full(fd,&status,1) || !write_full(fd,payload.data(),payload.size())) break;
  }
  ::close(fd);
}
int main(int argc,char** argv) {
  int port=9000; if(argc>1) port=std::stoi(argv[1]);
  int server=::socket(AF_INET,SOCK_STREAM,0); if(server<0) { perror("socket"); return 1; }
  int yes=1; setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof(yes));
  sockaddr_in addr{}; addr.sin_family=AF_INET; addr.sin_addr.s_addr=htonl(INADDR_ANY); addr.sin_port=htons(static_cast<std::uint16_t>(port));
  if(::bind(server,reinterpret_cast<sockaddr*>(&addr),sizeof(addr))<0) { perror("bind"); return 1; }
  if(::listen(server,128)<0) { perror("listen"); return 1; }
  std::cout<<"length-prefixed TCP echo gateway listening on "<<port<<"\n";
  while(true) { int fd=::accept(server,nullptr,nullptr); if(fd<0) { if(errno==EINTR) continue; perror("accept"); break; }
    std::thread(serve_client,fd).detach();
  }
  ::close(server); return 0;
}

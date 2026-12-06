#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
int main(int argc,char**argv){
  const char* host=argc>1?argv[1]:"127.0.0.1"; int port=argc>2?std::stoi(argv[2]):9000;
  int fd=socket(AF_INET,SOCK_STREAM,0); if(fd<0){perror("socket");return 1;}
  sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);if(inet_pton(AF_INET,host,&a.sin_addr)!=1){std::cerr<<"bad host\n";return 2;}
  if(connect(fd,reinterpret_cast<sockaddr*>(&a),sizeof(a))<0){perror("connect");return 1;}
  std::string msg="QUOTE|EXAMPLE|100.25|17";std::uint32_t n=htonl(static_cast<std::uint32_t>(msg.size()));
  if(send(fd,&n,4,0)!=4 || send(fd,msg.data(),msg.size(),0)!=(ssize_t)msg.size()){perror("send");return 1;}
  std::uint32_t rn;if(recv(fd,&rn,4,MSG_WAITALL)!=4){std::cerr<<"no length\n";return 1;}rn=ntohl(rn);
  std::vector<char> response(rn);if(recv(fd,response.data(),rn,MSG_WAITALL)!=(ssize_t)rn){std::cerr<<"short response\n";return 1;}
  assert(rn==msg.size()+1 && response[0]==0 && std::string(response.begin()+1,response.end())==msg);
  std::cout<<"PASS framed TCP echo: "<<msg<<"\n";close(fd);
}

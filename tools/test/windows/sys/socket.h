// Lets the PC build of filin, written for Linux, run on Windows (Winsock). Used by run.py only.
#pragma once
#include <fstream>
#include <sstream>
#define NOGDI
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include <io.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdlib>
#undef INPUT
#define F_SETFL 4
#define O_NONBLOCK 2048
struct WsaInit{WsaInit(){WSADATA d;WSAStartup(0x202,&d);timeBeginPeriod(1);}};static WsaInit wsaInit;
inline int sh_fcntl(int fd,int,int){u_long on=1;return ioctlsocket(fd,FIONBIO,&on);}
inline int sh_accept(int fd,sockaddr*a,int*l){SOCKET c=accept(fd,a,l);if(c==INVALID_SOCKET)return -1;u_long off=0;ioctlsocket(c,FIONBIO,&off);return (int)c;}
inline int sh_setsockopt(int s,int l,int o,const void*v,int n){if(o==SO_RCVTIMEO){DWORD ms=300;return setsockopt(s,l,o,(char*)&ms,4);}if(o==SO_REUSEADDR)return 0;return setsockopt(s,l,o,(const char*)v,n);}
inline int sh_port(int p){const char*e=getenv("FILIN_PORT");return e?atoi(e):p;}
inline int sh_close(int c){shutdown(c,SD_SEND);return closesocket(c);}
inline void sh_usleep(int){Sleep(1);}
#define fcntl sh_fcntl
#define accept sh_accept
#define setsockopt sh_setsockopt
inline int read(int c,char*b,size_t n){return recv(c,b,(int)n,0);}
inline int write(int c,char*b,size_t n){return ::send(c,b,(int)n,0);}
#define close(c) sh_close(c)
#define usleep sh_usleep
#define htons(p) (htons)(sh_port(p))

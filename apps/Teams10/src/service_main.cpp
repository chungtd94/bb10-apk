#include "BackgroundService.hpp"
#include "CrashLog.hpp"
#include <bb/Application>
#include <QDir>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>
static void serviceStage(const char *event){
 FILE *log=::fopen("data/teams10_startup.log","a");
 if(log){::fprintf(log,"Teams10 " TEAMS10_BUILD_VERSION ": %s\n",event);::fclose(log);}
}
int main(int argc,char **argv){
 CrashLog::install("Teams10 service");
 serviceStage("service before Application");
 bb::Application app(argc,argv);
 serviceStage("service Application created");
 int fd=::open((QDir::homePath()+"/teams10-service.lock").toUtf8().constData(),O_CREAT|O_RDWR,0600);
 if(fd<0){serviceStage("service lock open failed");return 1;}struct flock f;std::memset(&f,0,sizeof f);f.l_type=F_WRLCK;f.l_whence=SEEK_SET;if(::fcntl(fd,F_SETLK,&f)!=0){serviceStage("service already running");return 0;}
 serviceStage("service lock acquired");
 BackgroundService service;serviceStage("service polling ready");return bb::Application::exec();
}

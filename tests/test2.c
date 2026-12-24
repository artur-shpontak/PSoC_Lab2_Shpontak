#define main board
#include "lab2.c"
#undef main
int main(void){
#define RUN(s) do{out[0]=0;for(const char *p=s "\r";*p;p++)ProcessChar(*p);printf("%s",out);}while(0)
RUN("mul 6 7");assert(strstr(out,"\r\n42\r\n"));
RUN("mul 0 5");assert(strstr(out,"\r\n0\r\n"));
RUN("mul 4294967295 1");assert(strstr(out,"\r\n4294967295\r\n"));
RUN("mul 65536 65536");assert(strstr(out,"overflow"));
RUN("mul 2 x");assert(strstr(out,"usage"));
RUN("mul 10");assert(strstr(out,"usage"));
RUN("mul 4294967296 1");assert(strstr(out,"usage"));
RUN("ping");assert(strstr(out,"pong"));
RUN("echo hello world a b c");assert(strstr(out,"\r\nhello world a b c"));
RUN("led r on");assert(ledOn[0]);
RUN("blink g 500");uptimeMs=500;BlinkService();assert(ledOn[1]);uptimeMs=1000;BlinkService();assert(!ledOn[1]);
RUN("led all off");assert(!interval[1]&&!ledOn[0]);
RUN("blink g 5");assert(strstr(out,"usage"));RUN("stats");
RUN("led r on                                                ");assert(!ledOn[0]&&lineOverflowCount==1);

RUN("mul -1 3");assert(strstr(out,"usage"));
RUN("mul 3 4 5");assert(strstr(out,"usage"));
RUN("mul 65535 65537");assert(strstr(out,"4294967295"));
RUN("help");assert(strstr(out,"mul"));
for(int i=0;i<10;i++){RUN("ping");assert(strstr(out,"pong"));}
puts("10/10 ping replies (software input)");
RUN("info");RUN("uptime");
uint32 err=cmdErrCount;
RUN("foo");assert(cmdErrCount==err+1);
RUN("echo hello world");assert(strstr(out,"hello world"));
RUN("led x on");assert(strstr(out,"usage"));
RUN("led r");assert(strstr(out,"usage"));
RUN("led all on");assert(ledOn[0]&&ledOn[1]&&ledOn[2]);
RUN("led all toggle");assert(!ledOn[0]&&!ledOn[1]&&!ledOn[2]);
RUN("blink g 500");RUN("blink g off");assert(!interval[1]&&!ledOn[1]);
RUN("blink b 60001");assert(strstr(out,"usage"));
uptimeMs=0xfffffffau;RUN("blink b 10");uptimeMs=3;BlinkService();assert(!ledOn[2]);
uptimeMs=4;BlinkService();assert(ledOn[2]);RUN("led b off");assert(!ledOn[2]&&!interval[2]);
puts("PASS 2");return 0;}
#ifndef PH_VPN_KEY_POLICY_H
#define PH_VPN_KEY_POLICY_H
#include <stddef.h>
#include <wchar.h>
#include "vpn_recovery_policy.h"
/* Case sensitive opaque Tailscale auth key; only remove pasted outer whitespace.
   Do not accept CLI syntax, quotes, file paths, OAuth keys or internal spaces. */
#define VPN_KEY_MAX 512
static inline int vpn_key_normalize(wchar_t *s){
 size_t n=wcslen(s),a=0,b=n;
 while(a<b&&(s[a]==L' '||s[a]==L'\t'||s[a]==L'\r'||s[a]==L'\n'))a++;
 while(b>a&&(s[b-1]==L' '||s[b-1]==L'\t'||s[b-1]==L'\r'||s[b-1]==L'\n'))b--;
 size_t k=b-a;
 if(!k){s[0]=0;return 0;}
 if(k<=11||k>VPN_KEY_MAX||wcsncmp(s+a,L"tskey-auth-",11))return -1;
 for(size_t i=a+11;i<b;i++){wchar_t c=s[i];if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'_'))return -1;}
 wmemmove(s,s+a,k);s[k]=0;return 1;
}
enum { VK_PLAN_REFUSE, VK_PLAN_APPLY, VK_PLAN_ALREADY, VK_PLAN_APPROVAL };
/* V5.7: an explicit Apply action always replaces the current Tailscale
   identity. Only an absent/disabled service or a broken IP Helper dependency
   prevents an attempt; Running is deliberately NOT an Already shortcut. */
static inline int vpn_key_plan(int state){
 if(state==VR_MISSING||state==VR_DISABLED||state==VR_DEPENDENCY)return VK_PLAN_REFUSE;
 return VK_PLAN_APPLY;
}
/* Option B: if reauthentication did not produce a Running profile, clear any
   residual old identity that still appears connected/stopped/indeterminate. */
static inline int vpn_key_needs_logout(int command_ok,int state){
 if(command_ok&&state==VR_RUNNING)return 0;
 return state==VR_RUNNING||state==VR_STOPPED||state==VR_NOIP||state==VR_UNKNOWN;
}
/* Only fixed messages are exposed to UI/logs. CLI output may contain secrets. */
#define VPN_UP_PREFS L"up --unattended=true --accept-dns=false --timeout=45s --force-reauth"
#define VPN_SET_PREFS L"set --unattended=true --accept-dns=false"
enum { VK_DIAG_OTHER, VK_DIAG_FLAGS, VK_DIAG_KEY, VK_DIAG_NETWORK, VK_DIAG_TIMEOUT, VK_DIAG_POLICY };
static inline int vpn_contains_ci(const char *text,const char *needle){
 for(;*text;text++){const char *a=text,*b=needle;while(*a&&*b&&tolower((unsigned char)*a)==tolower((unsigned char)*b)){a++;b++;}if(!*b)return 1;}return 0;
}
static inline int vpn_cli_diagnostic(const char *text,int timed_out){
 if(vpn_contains_ci(text,"non-default flags")||vpn_contains_ci(text,"changing settings via")||vpn_contains_ci(text,"all non-default"))return VK_DIAG_FLAGS;
 if(vpn_contains_ci(text,"auth key")||vpn_contains_ci(text,"authkey")||vpn_contains_ci(text,"auth-key")){
  if(vpn_contains_ci(text,"invalid")||vpn_contains_ci(text,"expired")||vpn_contains_ci(text,"revoked")||vpn_contains_ci(text,"already used")||vpn_contains_ci(text,"not found")||vpn_contains_ci(text,"not valid"))return VK_DIAG_KEY;
 }
 if(vpn_contains_ci(text,"access denied")||vpn_contains_ci(text,"policy")||vpn_contains_ci(text,"permission denied"))return VK_DIAG_POLICY;
 if(vpn_contains_ci(text,"no such host")||vpn_contains_ci(text,"connection refused")||vpn_contains_ci(text,"network is unreachable")||vpn_contains_ci(text,"dial tcp")||vpn_contains_ci(text,"tls handshake")||vpn_contains_ci(text,"certificate")||vpn_contains_ci(text,"proxyconnect"))return VK_DIAG_NETWORK;
 if(timed_out||vpn_contains_ci(text,"timeout")||vpn_contains_ci(text,"timed out")||vpn_contains_ci(text,"deadline exceeded"))return VK_DIAG_TIMEOUT;
 return VK_DIAG_OTHER;
}
/* Tailscale prints a suggested up command when prior flags would be lost.
   Never execute that command or copy its key. Rebuild only allowlisted flags
   from one exact suggestion line, with restricted values and bounded length.
   Unknown/custom control server, malformed or conflicting flags => refuse. */
static inline int vpn_retry_suffix(const char *text,wchar_t *out,size_t cap){
 static const char *const names[]={"--accept-routes","--shields-up","--exit-node-allow-lan-access","--advertise-exit-node","--ssh","--webclient","--posture-checking","--hostname","--exit-node","--advertise-routes","--advertise-tags"};
 const char *line=NULL,*p=text;unsigned seen=0;size_t used=0;int base=0;
 if(!cap)return 0;out[0]=0;
 for(;*p;){const char *end=strchr(p,'\n');if(!end)end=p+strlen(p);const char *q=p;while(q<end&&(*q==' '||*q=='\t'))q++;
  if((size_t)(end-q)>=13&&!memcmp(q,"tailscale up ",13)){if(line)return 0;line=q+13;}
  p=*end?end+1:end;
 }
 if(!line)return 0;p=line;
 while(*p&&*p!='\r'&&*p!='\n'){
  while(*p==' '||*p=='\t')p++;if(!*p||*p=='\r'||*p=='\n')break;
  char token[768];size_t n=0;char quote=0;
  while(*p&&*p!='\r'&&*p!='\n'){
   char c=*p;if(!quote&&(c==' '||c=='\t'))break;p++;
   if(c=='\''||c=='"'){if(!quote){quote=c;continue;}if(quote==c){quote=0;continue;}}
   if(n+1>=sizeof(token))return 0;token[n++]=c;
  }
  if(quote||!n)return 0;token[n]=0;
  if(!strncmp(token,"--auth-key=",11)){if((base&1)||!token[11])return 0;base|=1;continue;}
  if(!strcmp(token,"--unattended")||!strcmp(token,"--unattended=true")){if(base&2)return 0;base|=2;continue;}
  if(!strcmp(token,"--accept-dns=false")){if(base&4)return 0;base|=4;continue;}
  if(!strcmp(token,"--timeout=45s")){if(base&8)return 0;base|=8;continue;}
  if(!strcmp(token,"--force-reauth")){if(base&16)return 0;base|=16;continue;}
  size_t i;const char *value=NULL;
  for(i=0;i<sizeof(names)/sizeof(names[0]);i++){size_t len=strlen(names[i]);if(!strncmp(token,names[i],len)&&(token[len]=='='||!token[len])){value=token[len]=='='?token+len+1:NULL;break;}}
  if(i==sizeof(names)/sizeof(names[0])||(seen&(1u<<i)))return 0;
  if(i<7){if(value&&strcmp(value,"true")&&strcmp(value,"false"))return 0;}
  else {if(!value||!*value)return 0;for(const char *q=value;*q;q++){unsigned char c=(unsigned char)*q;if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||strchr(".:-_,/",c)))return 0;}}
  if(used+1+n>=cap)return 0;out[used++]=L' ';for(size_t j=0;j<n;j++)out[used++]=(unsigned char)token[j];out[used]=0;seen|=1u<<i;
 }
 return seen!=0;
}
#endif

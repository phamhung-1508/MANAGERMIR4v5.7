
#include <stdio.h>
#include <wchar.h>
#include "vpn_key_policy.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL at line %d\n",__LINE__);return 1;}}while(0)
int main(void){
 const struct {const wchar_t *in;int result;const wchar_t *out;} cases[]={
 {L"",0,L""},{L" \t\r\n",0,L""},{L"tskey-auth-TEST_12-abc",1,L"tskey-auth-TEST_12-abc"},
 {L"\t tskey-auth-TEST123 \r\n",1,L"tskey-auth-TEST123"},{L"tskey-auth-",-1,NULL},
 {L"TSKEY-AUTH-a",-1,NULL},{L"tskey-api-abc",-1,NULL},{L"file:C:\\foo",-1,NULL},
 {L"tskey-auth-a\" --reset",-1,NULL},{L"tskey-auth-a b",-1,NULL},{L"tskey-auth-a\nb",-1,NULL},
 {L"tskey-auth-a&b",-1,NULL},{L"tskey-auth-a/../../x",-1,NULL},{L"tskey-auth-a\u4e2d",-1,NULL}
 };
 wchar_t key[VPN_KEY_MAX+2];for(size_t i=0;i<sizeof(cases)/sizeof(*cases);i++){wcscpy(key,cases[i].in);CHECK(vpn_key_normalize(key)==cases[i].result);if(cases[i].out)CHECK(!wcscmp(key,cases[i].out));}
 wcscpy(key,L"tskey-auth-");for(int i=11;i<VPN_KEY_MAX+1;i++)key[i]=L'a';key[VPN_KEY_MAX+1]=0;CHECK(vpn_key_normalize(key)==-1);key[VPN_KEY_MAX]=0;CHECK(vpn_key_normalize(key)==1);
 for(int state=VR_IDLE;state<=VR_TCP_FAIL;state++){
 int expected=(state==VR_MISSING||state==VR_DISABLED||state==VR_DEPENDENCY)?VK_PLAN_REFUSE:VK_PLAN_APPLY;
 CHECK(vpn_key_plan(state)==expected);
 }
 CHECK(!vpn_key_needs_logout(1,VR_RUNNING));
 CHECK(vpn_key_needs_logout(0,VR_RUNNING));
 CHECK(vpn_key_needs_logout(0,VR_STOPPED));CHECK(vpn_key_needs_logout(0,VR_NOIP));CHECK(vpn_key_needs_logout(0,VR_UNKNOWN));
 CHECK(!vpn_key_needs_logout(0,VR_LOGIN));CHECK(!vpn_key_needs_logout(0,VR_NOSTATE));CHECK(!vpn_key_needs_logout(0,VR_APPROVAL));
 CHECK(!vpn_key_needs_logout(1,VR_APPROVAL));
 CHECK(vpn_cli_diagnostic("Error: changing settings via 'tailscale up' requires mentioning all non-default flags",0)==VK_DIAG_FLAGS);
 CHECK(vpn_cli_diagnostic("INVALID AUTH KEY",0)==VK_DIAG_KEY);
 CHECK(vpn_cli_diagnostic("authkey expired",0)==VK_DIAG_KEY);
 CHECK(vpn_cli_diagnostic("auth-key already used",0)==VK_DIAG_KEY);
 CHECK(vpn_cli_diagnostic("dial tcp: lookup controlplane: no such host",0)==VK_DIAG_NETWORK);
 CHECK(vpn_cli_diagnostic("TLS handshake timeout",0)==VK_DIAG_NETWORK);
 CHECK(vpn_cli_diagnostic("permission denied",0)==VK_DIAG_POLICY);
 CHECK(vpn_cli_diagnostic("",1)==VK_DIAG_TIMEOUT);
 CHECK(vpn_cli_diagnostic("context deadline exceeded",0)==VK_DIAG_TIMEOUT);
 CHECK(vpn_cli_diagnostic("other error",0)==VK_DIAG_OTHER);
 CHECK(!wcscmp(VPN_SET_PREFS,L"set --unattended=true --accept-dns=false"));
 CHECK(wcsstr(VPN_UP_PREFS,L"--accept-dns=false")&&wcsstr(VPN_UP_PREFS,L"--unattended=true")&&wcsstr(VPN_UP_PREFS,L"--force-reauth")&&!wcsstr(VPN_UP_PREFS,L"--reset"));
 wchar_t suffix[1024];
 CHECK(vpn_retry_suffix("error\n\t tailscale up --auth-key='file:C:\\Program Files\\key.tmp' --accept-dns=false --unattended --timeout=45s --force-reauth --accept-routes=false --hostname=PC-1\r\n",suffix,1024));
 CHECK(!wcscmp(suffix,L" --accept-routes=false --hostname=PC-1"));
 CHECK(vpn_retry_suffix("\n tailscale up --shields-up --advertise-routes=192.168.0.0/24,10.0.0.0/8 --exit-node=100.64.1.1 --advertise-tags=tag:server\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --login-server=https://evil.example --accept-routes=false\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --reset --accept-routes=false\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --auth-key=SECRET --accept-routes=false --accept-routes=true\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --hostname='a;whoami'\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --unattended --accept-dns=false\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --hostname=PC1\n tailscale up --hostname=PC2\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --hostname=PC1\n",suffix,3));
 CHECK(!vpn_retry_suffix("\n tailscale up --hostname='unterminated\n",suffix,1024));
 CHECK(!vpn_retry_suffix("\n tailscale up --accept-dns=true --hostname=PC1\n",suffix,1024));
 /* Deterministic malformed-suggestion fuzz: no out-of-bounds/unterminated output. */
 unsigned rng=12345;for(int i=0;i<10000;i++){char sample[160]="tailscale up ";size_t n=13;for(;n<sizeof(sample)-1;n++){rng=rng*1664525u+1013904223u;unsigned c=(rng>>24)&127u;if(!c)break;sample[n]=(char)c;}sample[n]=0;int accepted=vpn_retry_suffix(sample,suffix,1024);if(accepted)CHECK(wcslen(suffix)<1024&&!wcsstr(suffix,L"--auth-key")&&!wcsstr(suffix,L"--reset"));}
 puts("vpn-key-policy PASS: 16 format cases + all 19 VPN states + 9 Option-B logout cases + 12 diagnostics/preferences checks + 12 retry checks");return 0;
}

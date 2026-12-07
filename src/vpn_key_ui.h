#ifndef PH_VPN_KEY_UI_H
#define PH_VPN_KEY_UI_H
#include "vpn_recovery.h"
#include "vpn_key_policy.h"
/* One UI instance per application. Worker owns only its local secret and
   publishes results via thread completion; no UI calls on worker thread. */
#define ID_VPN_KEY_APPLY 170
#define ID_VPN_KEY_EDIT 171
static HWND vk_label,vk_edit,vk_btn,vk_line;
static HANDLE vk_thread;
static struct {wchar_t key[VPN_KEY_MAX+1],ip[64];HANDLE stop;int result,state;} vk_job;
static DWORD WINAPI vk_run(void *unused){(void)unused;vk_job.result=vpn_key_apply(vk_job.key,vk_job.stop,&vk_job.state,vk_job.ip);SecureZeroMemory(vk_job.key,sizeof(vk_job.key));return 0;}
static void vk_create(HWND h){
 vk_label=ctl(h,L"STATIC",L"Auth Key VPN:",0,0);
 vk_edit=ctl(h,L"EDIT",L"",ES_PASSWORD|ES_AUTOHSCROLL|WS_TABSTOP,ID_VPN_KEY_EDIT);
 SendMessageW(vk_edit,EM_SETPASSWORDCHAR,L'*',0);SendMessageW(vk_edit,EM_SETLIMITTEXT,VPN_KEY_MAX,0);
 vk_btn=ctl(h,L"BUTTON",L"Áp dụng KEY",WS_TABSTOP,ID_VPN_KEY_APPLY);
 vk_line=ctl(h,L"STATIC",L"Áp dụng KEY mới sẽ thay phiên xác thực VPN hiện tại; nếu thất bại, VPN có thể bị ngắt. LAN vẫn độc lập.",0,0);
}
static void vk_layout(int w,int y){place(vk_label,12,y+3,122,23);place(vk_edit,136,y,w-282,26);place(vk_btn,w-138,y,126,26);place(vk_line,12,y+28,w-24,22);}
static BOOL vk_apply(HWND h,HANDLE stop){
 (void)h;
 if(vk_thread)return FALSE;
 wchar_t key[VPN_KEY_MAX+1]={0};GetWindowTextW(vk_edit,key,(int)(sizeof(key)/sizeof(key[0])));int valid=vpn_key_normalize(key);
 if(valid<=0){SetWindowTextW(vk_line,valid==0?L"Không có KEY: giữ nguyên LAN/VPN.":L"KEY không hợp lệ: cần Auth Key Tailscale (tskey-auth-...).");SecureZeroMemory(key,sizeof(key));return FALSE;}
 ZeroMemory(&vk_job,sizeof(vk_job));wcscpy_s(vk_job.key,(sizeof(vk_job.key)/sizeof(vk_job.key[0])),key);SecureZeroMemory(key,sizeof(key));vk_job.stop=stop;
 SetWindowTextW(vk_edit,L"");SendMessageW(vk_edit,EM_EMPTYUNDOBUFFER,0,0);EnableWindow(vk_edit,FALSE);EnableWindow(vk_btn,FALSE);
 SetWindowTextW(vk_line,L"Đang áp dụng KEY, kiểm tra dịch vụ và IPv4 VPN...");vk_thread=CreateThread(NULL,0,vk_run,NULL,0,NULL);
 if(!vk_thread){SecureZeroMemory(&vk_job,sizeof(vk_job));EnableWindow(vk_edit,TRUE);EnableWindow(vk_btn,TRUE);SetWindowTextW(vk_line,L"Không tạo được luồng xác thực; nhập lại KEY.");return FALSE;}return TRUE;
}
/* Return TRUE after any completed attempt, letting caller refresh IP/firewall. */
static BOOL vk_poll(void){
 if(!vk_thread||WaitForSingleObject(vk_thread,0)!=WAIT_OBJECT_0)return FALSE;
 CloseHandle(vk_thread);vk_thread=NULL;wchar_t line[280];const wchar_t *t;
 switch(vk_job.result){case VK_OK:t=L"VPN đã có IPv4";break;case VK_ALREADY:t=L"VPN đã kết nối";break;case VK_BUSY:t=L"VPN đang phục hồi; nhập lại KEY và thử sau";break;case VK_MISSING:t=L"Chưa cài Tailscale hoặc thiếu dịch vụ; LAN vẫn dùng được";break;case VK_DISABLED:t=L"Dịch vụ Tailscale bị Disabled; cần quản trị viên";break;case VK_SERVICE:t=L"Không khởi động được dịch vụ Tailscale";break;case VK_APPROVAL:t=L"Chờ quản trị mạng phê duyệt thiết bị; KEY cũ không được khôi phục.";break;case VK_NOT_READY:t=L"VPN chưa sẵn sàng; không khôi phục KEY cũ.";break;case VK_REJECTED:t=L"KEY mới chưa xác thực thành công; không khôi phục KEY cũ.";break;case VK_FLAGS:t=L"VPN có tùy chọn khác không mặc định; đã thử ghép các cờ được hỗ trợ. Không khôi phục KEY cũ.";break;case VK_BAD_KEY:t=L"Auth Key bị từ chối: kiểm tra hết hạn, thu hồi hoặc đã dùng.";break;case VK_NETWORK:t=L"Không tới được máy chủ Tailscale: kiểm tra Internet, DNS, proxy và giờ hệ thống.";break;case VK_TIMEOUT:t=L"Hết thời gian xác thực VPN; kiểm tra mạng và trạng thái thiết bị.";break;case VK_POLICY:t=L"Tailscale từ chối quyền hoặc chính sách; kiểm tra quản trị mạng.";break;case VK_LOGOUT:t=L"KEY mới thất bại; không xác nhận được đăng xuất KEY cũ. VPN có thể vẫn đang dùng cấu hình cũ; kiểm tra Tailscale.";break;case VK_STORAGE:t=L"Không tạo được file KEY tạm an toàn";break;case VK_CLEANUP:t=L"Không xóa được file KEY tạm: thu hồi KEY, kiểm tra thư mục cài";break;default:t=L"Đã hủy xác thực";break;}
 if(vk_job.result==VK_OK||vk_job.result==VK_ALREADY)swprintf_s(line,(sizeof(line)/sizeof(line[0])),L"%ls: %ls",t,vk_job.ip);
 else if(vk_job.result==VK_NOT_READY||vk_job.result==VK_REJECTED||vk_job.result==VK_FLAGS||vk_job.result==VK_BAD_KEY||vk_job.result==VK_NETWORK||vk_job.result==VK_TIMEOUT||vk_job.result==VK_POLICY)swprintf_s(line,(sizeof(line)/sizeof(line[0])),L"%ls | %ls%ls",t,vpn_recovery_text(vk_job.state),(vk_job.state==VR_LOGIN||vk_job.state==VR_NOSTATE||vk_job.state==VR_STOPPED)?L" | VPN đã ngắt theo phương án B":L"");
 else wcscpy_s(line,(sizeof(line)/sizeof(line[0])),t);
 SetWindowTextW(vk_line,line);SecureZeroMemory(&vk_job,sizeof(vk_job));EnableWindow(vk_edit,TRUE);EnableWindow(vk_btn,TRUE);return TRUE;
}
static void vk_shutdown(void){if(vk_thread){WaitForSingleObject(vk_thread,INFINITE);CloseHandle(vk_thread);vk_thread=NULL;}SecureZeroMemory(&vk_job,sizeof(vk_job));}
#endif

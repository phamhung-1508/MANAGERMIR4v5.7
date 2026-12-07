# ManagerMir4G V5.7 — MG Master / MG Agent

Windows x64 C17 Master / Agent. Based on V4.2 (which includes V4.1 Hotfix 1). Full source tree TOOL MIR sync to Apps with opt-in, relative paths, protected staging and rollback. Source folder selector directly on Master UI. Below Normal CPU optimization and CPU/RAM telemetry retained; three RAM/restore commands retired. No application Auto Update or ReleaseManager.

Read [HUONG-DAN-V5.4.md](HUONG-DAN-V5.4.md) first. Historical guides: [LICH-SU-PHIEN-BAN.md](LICH-SU-PHIEN-BAN.md). Windows build and real deployment tests remain pending; keep the previous installers and backup Apps. See TESTING.md.

Rebuild 4.3.1: separate Setup filenames, native helper deadlines, Windows filesystem and installer smoke tests in CI. See HUONG-DAN-V4.3.md.

4.3.2: sync preparation, commit and recovery no longer require configured or recognized XT/TINKER paths. The new lifecycle test uses the actual Agent functions with mocked I/O. Existing authenticated opt-in and conflict protection remain.

V4.4: fixes the stale ToolSync43 gate, preserving retired staging folders without deleting backups. Detailed authenticated transfer states and a real Windows loopback tree-transfer regression. No change to pairing keys, installer helper logic or application-recognition modules.

V4.5: independent official MIR4 Launcher/game update helper based on Hotfix 3, persistent wait-for-Master hold, launcher path selector, authenticated command and status. No automatic login. English tested in standalone predecessor; integrated Windows build and Chinese game remain unverified.

Official package: adds independent Agent-only VRAM fatal-dialog acknowledgement; no mouse, termination, automatic restart or modification of game update hold. V4.5.0 version retained; distinct Official artifact name. See guide and TESTING.md.

### Official Hotfix 2
Build `MANAGERMIR4v4.5-Official-Hotfix2-All-In-One-x64`. Fixes game updater startup on missing game client, checks existing approved administrator token and logs specific failures. Install new Agent Setup to replace both Agent and its game-update helper; existing V4.5 Master remains compatible. No UAC bypass or global security setting changes. See HUONG-DAN-V4.5.md and TESTING.md.

### Official Hotfix 3
`MANAGERMIR4v4.5-Official-Hotfix3-All-In-One-x64`: signed game-stage status, disappearance detection, helper heartbeat watchdog and remote stop with verified cleanup. Upgrade both Master and Agent. Existing pairing/config retained. Windows integration tests are still required; see TESTING.md.

### V4.6
Exact supplied Official Hotfix 3 base. Full transfer retained, mandatory authenticated SHA-256 per file, verifies staged and final Apps bytes before DONE, requires configured/learned XT/TINKER EXE paths in the source, stays paused on failed/interrupted transaction. New T46 capability isolates old sync protocol. Upgrade both Master and Agent. See V4.6 guide and TESTING.md.

### V4.7
Exact V4.6 ZIP baseline. Separate UPDATE TINKER, UPDATE XT and UPDATE all Apps, three persistent sources, authenticated T47 scope, destination resolved from Agent configuration, selected-tool-only pause/quiet/restart and SHA-256 verification. Scoped transactions use ToolJournal47 and ToolSync47. Upgrade both roles; see the V4.7 guide.

### V4.8
Exact V4.7 source baseline. Refresh selected XT/TINKER profiles only after verified DONE, before re-enabling AUTO; allow old learned runtime names to disappear within the same protected package. Launcher path must remain configured and present in source. One persisted trial, existing unique process/job evidence and stable observation required. T47 wire and ToolJournal47 unchanged. See guide and TESTING.md.

### V4.9
- Full Apps: stop both verified tools, persist both AUTO OFF, copy individual verified source files, skip locked/conflicting targets, no backup/rollback, no automatic restart. Scoped XT/TINKER unchanged. T49 TOOL MIR negotiation requires both upgraded.

### V5.0
Exact V4.9 source base. Optional masked VPN Auth Key input in both windows, local asynchronous Apply, existing Tailscale service start (if permitted) and IPv4 verification. No installer key page. No app-config secret persistence; restricted temporary CLI key file is removed on normal completion. Existing authenticated VPN is retained, no forced logout/reset, pairing and LAN unchanged. No VRAM changes. See V5.0 guide and TESTING.md.

### V5.0.1 – BUILD hotfix

Khắc phục lỗi liên kết MSVC LNK2019/LNK1120 do `_countof` ở module nhập KEY. Tính năng không đổi. Artifact mới `MANAGERMIR4v5.0.1-All-In-One-x64`. Xem mục hotfix trong HUONG-DAN-V5.0.md.

### V5.1.0 – VRAM

Sửa thứ tự gửi xác nhận popup VRAM, hỗ trợ ID nút OK khác chuẩn, thử đóng đúng hộp thoại có kiểm soát và cộng dồn số popup đã xác nhận biến mất trên Agent. Cột mới trên Master nhận bộ đếm đã ký. Xem tài liệu V5.1 trong LICH-SU-PHIEN-BAN.md. Artifact `MANAGERMIR4v5.1.0-All-In-One-x64`; nâng cả Master/Agent để sử dụng đủ tính năng. Không đổi logic VPN và UPDATE của V5.0.1.

### V5.2.0 – VRAM recovery

Expanded trusted game-path recognition, Win32 dialog class and button handling, five bounded close attempts and periodic gate/scan diagnostics. Same V5.1 wire and persistent counter. Historical documentation is consolidated; no tests removed. See HUONG-DAN-V5.3.md.

### V5.3.0 – XT residual processes
XT-only verified package cleanup and headless recovery. TINKER lifecycle and VRAM wire unchanged.


### V5.4.0 — RenderScaleDX11 1.1
Original DLL embedded in Agent with byte-for-byte verification. New authenticated Master FPS menus and Agent FPS/graphics/path/log menus; remote FPS only updates existing config, no game restart. Cold graphics/installation/removal requires all Auto off and games closed. Historical V5.3 guide and portable result logs consolidated to keep the 100-file upload limit. See HUONG-DAN-V5.4.md and TESTING.md for test boundaries.

### V5.4.1 — VRAM diagnostic hotfix
Accept verified native OK button ID 2, fatal rendering-resource signature, exact RenderScale executable path and 60-second retry cooldown. No protocol or RenderScale binary changes. See HUONG-DAN-V5.4.md for deployment and test limitations.

### V5.5.1 — Giao diện menu Agent

- Tô nền hai mục menu gốc TOOL MIR (xanh dương) và FPS / ĐỒ HỌA MIR4 (xanh lá), chữ đậm; không thêm nhãn rời.
- Giữ menu con, ID lệnh, RenderScale và toàn bộ logic tự động V5.5. Khôi phục chiều rộng banner. Đồng bộ phiên bản bộ cài 5.5.1.
- Kiểm tra trên Windows: mở cả hai menu bằng chuột và bàn phím, chọn lệnh, thu nhỏ/phóng to cửa sổ và thử chế độ tương phản cao.


## V5.6 — MIR4 WATCHDOG
Nền: ZIP SOURCE MANAGERMIR4v5.5.1 do người dùng cung cấp. Build bằng Actions `Build Windows All In One x64`, artifact `ManagerMir4G-V5.6-All-In-One-x64`, gồm `ManagerMir4G Master V5.6.exe` và `ManagerMir4G Agent V5.6.exe`. Đóng hẳn Master/Agent cũ trước khi cài đè, giữ nguyên tài khoản, registry, Apps và ID tác vụ. Cả hai tiến trình có tên `ManagerMir4G.exe`, phân biệt thư mục Master/Agent. Menu WATCHDOG mặc định bật; quét 10 giây, xác nhận 60 giây (7 mẫu liên tiếp), bỏ qua tiến trình dưới 180 giây, xác minh lại danh tính và trạng thái treo trước khi kết thúc. Không xác định được game đứng hình nhưng vẫn phản hồi Windows. Cột Master hiển thị bộ đếm đã lưu trên Agent; `--` khi offline, chưa hỗ trợ hoặc không lưu được. Nâng cả Master/Agent trước khi sử dụng TOOL MIR; Master V5.6 vẫn nhận trạng thái cơ bản từ Agent V5.5.1 nhưng không nhận bộ đếm VRAM từ Agent cũ. Xem TESTING.md; Windows và game thực tế chưa được kiểm thử ở đây.

## V5.6.1 — Tailscale / LAN recovery
Nền chính xác: ManagerMir4G-V5.6-FULL.zip. Build bằng Actions **Build Windows All In One x64**, artifact `ManagerMir4G-V5.6.1-All-In-One-x64`, gồm `ManagerMir4G Master V5.6.1.exe` và `ManagerMir4G Agent V5.6.1.exe`. Đóng hẳn ứng dụng cũ trước khi cài đè. Không thay cấu trúc Config, giao thức, ID tác vụ, thư mục cài, WATCHDOG hoặc DLL. Master/Agent V5.6.1 tương thích giao thức V5.6.
- Cả hai Setup mặc định chuyển các hồ sơ mạng **đang kết nối** từ Public sang Private bằng Windows Network List Manager, kiểm tra lại category và ghi log số lượng thành công/thất bại. Không đổi DomainAuthenticated, không vượt GPO, không tắt Firewall. Bỏ chọn tùy chọn này trên mạng không tin cậy; cài silent có `/KEEP_NETWORK_PROFILE=1`. Không theo dõi hoặc tự đổi các mạng mới trong tương lai.
- Tùy chọn mặc định của Setup (trừ LAN-only): `tailscale set --unattended=true --accept-dns=false`, giữ tài khoản, không reset. Có thể bỏ chọn hoặc dùng `/KEEP_VPN_PREFS=1`; `/LANONLY=1` không thay cấu hình Tailscale. Không ghi đè dịch vụ Tailscale Disabled hoặc chính sách quản trị. Chức năng VPN riêng Manual/dừng khi đóng vẫn là tùy chọn riêng.
- Auth Key: giữ file tạm có ACL admin/SYSTEM và xóa sau khi CLI kết thúc, không ghi KEY hoặc output CLI vào log. Lệnh up có đủ hai tham số yêu cầu. Tự thử lại tối đa một lần nếu CLI từ chối do thiếu cờ, chỉ tái tạo các cờ phổ biến nằm trong allowlist của `vpn_retry_suffix` (accept-routes, shields-up, exit-node-allow-lan-access, advertise-exit-node, ssh, webclient, posture-checking, hostname, exit-node, advertise-routes, advertise-tags). Không chạy nguyên văn lệnh gợi ý, không sao chép KEY từ output, từ chối cờ lạ, reset, login-server, chuỗi không hợp lệ. Nếu có cấu hình đặc biệt không hỗ trợ, xử lý thủ công trong Tailscale. Máy đã kết nối không bị đăng nhập lại; Stopped thử reconnect không dùng KEY trước.
- Tự phục hồi VPN dùng `tailscale up` không cờ để giữ mọi thiết lập hiện hữu, giới hạn timeout từ tiến trình quản lý; nếu phục hồi thành công mới set unattended và xác minh Running + IPv4 VPN. Không thể tự đăng nhập nếu không có tài khoản/KEY hợp lệ. Agent vẫn phải kiểm tra TCP 47321 để chứng minh kết nối Master.
- UI phân loại lỗi thiếu tham số, KEY không hợp lệ/hết hạn, mạng/DNS/proxy/TLS, timeout, quyền/chính sách và trạng thái cần phê duyệt. Các phân loại dựa vào thông báo CLI chỉ mang tính chẩn đoán, không suy diễn nếu không nhận diện được. Không dùng KEY đã lộ trong ảnh; thu hồi và tạo KEY mới.
- Kiểm thử cục bộ: 24/24 suite portable + 3/3 UBSan, bao gồm 10.000 đầu vào lỗi giả lập cho parser. Chưa chạy native MSVC, Inno Setup, Tailscale hay MIR4 thực tế; cần build GitHub và thử trên một máy. Xem TESTING.md.


## V5.7 — thay Auth Key Tailscale và sắp xếp máy con
Nền mã nguồn: `ManagerMir4G-V5.6.1-FULL.zip` (100 file). Giữ nguyên các chức năng V5.6.1.

- Master và Agent: khi bấm **Áp dụng KEY**, dùng `tailscale up --force-reauth` với Auth Key mới. KEY được đưa qua file tạm ACL chỉ dành cho SYSTEM/Administrators, không đưa trực tiếp vào command line và file tạm được xóa sau thao tác. Duy trì `--accept-dns=false`, `--unattended=true`; không dùng `--reset`. Nếu lần xác thực mới thất bại, không khôi phục KEY cũ; nếu profile cũ vẫn còn Running/Stopped/không rõ trạng thái thì thử `tailscale logout` để thực thi phương án B. LAN vẫn độc lập.
- Master: giữ chuột trên ô `↕ STT` để kéo một Agent lên/xuống. Thứ tự được lưu riêng trong registry DPAPI (`DisplayOrder57`), độc lập với slot thiết bị và dữ liệu lệnh; Agent mới được thêm cuối danh sách, thiết bị bị xóa/slot tái sử dụng được loại khỏi thứ tự cũ. Ctrl/Shift/kéo chọn nhiều máy vẫn dùng ở các cột còn lại.
- Thứ tự kéo thả và Auth Key mới chưa được kiểm thử trực tiếp trên Windows/Tailscale thật trong môi trường phát triển này. Cần chạy workflow Windows Actions để build MSVC, CTest và smoke test bộ cài trước khi triển khai hàng loạt.

# Tuần 1 — Đặc tả FR/MF/RQ/AC & Policy G0 (`POS-60`)

- **Baseline kỹ thuật:** Odoo 19.0 (`erp_pos_student` phụ thuộc `point_of_sale`; đối tượng chính `pos.order` / `pos.order.line`; thay đổi UI POS phải đối chiếu Owl/assets Odoo 19.0, không chỉ làm form backend).
- **Nguồn đối chiếu:** `README.md`, `CUSTOMIZATION.md`, `EXAMPLES.md`, `REQUIREMENTS.md` (ngày chuyển thể 16/12/2026).
- **Quy trình tích hợp:** Chỉ Leader duyệt kế hoạch và merge vào repo gốc.

---

## 1. Bảng ánh xạ FR / MF / RQ / AC

| Mã | Loại | Nội dung chính & ràng buộc cốt lõi | Nguồn |
| :--- | :--- | :--- | :--- |
| `POS-FR-01` / `POS-MF-01` / `POS-AC-01` | FR / MF / AC | Mở ca & kiểm tra quầy: ghi người phụ trách, tiền đầu ca, tránh chồng ca; cảnh báo thiếu cấu hình thanh toán; không có hai ca hoạt động trái chính sách | `REQUIREMENTS.md` (mục 5, 6, 11) |
| `POS-FR-02` / `POS-MF-02` / `POS-AC-02` | FR / MF / AC | Lập giỏ hàng & áp ưu đãi: kiểm tra tồn/giá, xin duyệt phần vượt quyền; tổng tính ở máy chủ khớp ưu đãi được duyệt | `REQUIREMENTS.md` (mục 5, 6, 11) |
| `POS-FR-03` / `POS-MF-03` / `POS-AC-03` | FR / MF / AC | Thu tiền & hoàn tất bán hàng: tham chiếu duy nhất, dấu vết tiền/đơn/kho, giữ đối soát nếu chưa rõ kết quả/lỗi kho; chống thu & xuất kho lặp | `REQUIREMENTS.md` (mục 5, 6, 11) |
| `POS-FR-04` / `POS-MF-04` / `POS-AC-04` | FR / MF / AC | Trả hàng & hoàn tiền tại quầy: liên kết giao dịch gốc, duyệt hoàn, nhập lại/cách ly kho; tổng lượng/tiền hoàn không vượt phần đủ điều kiện | `REQUIREMENTS.md` (mục 5, 6, 11) |
| `POS-FR-05` / `POS-MF-05` / `POS-AC-05` | FR / MF / AC | Chốt ca & đối soát tiền: thu/chi theo phương thức, thực đếm, lý do chênh lệch, người xác nhận; không sửa trực tiếp giao dịch ca đã chốt để che lệch | `REQUIREMENTS.md` (mục 5, 6, 11) |
| `POS-RQ-CORE-01..05` | RQ-CORE | Hợp đồng dữ liệu, khóa/version, transaction, idempotency, ACL/audit cho từng MF-01..05; mock chỉ dùng kiểm thử hợp đồng, không thay end-to-end | `REQUIREMENTS.md` (mục 12), `EXAMPLES.md` |
| `POS-FR-06` / `POS-MF-06` / `POS-AC-06` (`POS-AI-01`) | FR / MF / AC / RQ | Gợi ý bổ sung giỏ hàng tại quầy (Top-5 item, lý do tương quan giỏ, mốc giá): tự huấn luyện sequence/basket + negative sampling, lọc tồn/giá ngoài model; đủ 10 RQ (`POS-AI-01-RQ-01..10`), ngưỡng Ranking/semantic search, >=30 ca tích hợp, >=20 lỗi phân tích | `README.md`, `CUSTOMIZATION.md`, `REQUIREMENTS.md` (mục 5, 10, 13.1) |
| `POS-FR-07` / `POS-MF-07` / `POS-AC-07` (`POS-AI-02`) | FR / MF / AC / RQ | Tóm tắt sản phẩm có ràng buộc số liệu tại quầy (highlights, điều kiện áp dụng, nguồn từng claim, không tự sinh giá/tồn): fine-tune adapter/LoRA + schema/validator số liệu & grounding; đủ 10 RQ (`POS-AI-02-RQ-01..10`), ngưỡng Grounded generation, >=30 ca tích hợp, >=20 lỗi phân tích | `README.md`, `CUSTOMIZATION.md`, `REQUIREMENTS.md` (mục 5, 10, 13.2) |
| `NFR / AC-CHUNG` | NFR / AC | Bảo mật/HTTPS, kiểm tra quyền server (URL trực tiếp, export, attachment, RPC, job), chống lặp, tác vụ nền có trạng thái/mã theo dõi, audit, install/upgrade sạch, không dùng `uninstall` để rollback | `CUSTOMIZATION.md`, `EXAMPLES.md`, `REQUIREMENTS.md` (mục 3, 8, 10, 14) |

---

## 2. Policy G0 cần chốt trước khi code

- **Phân quyền & kiểm tra máy chủ:** Mọi thao tác phải kiểm tra quyền tại server (kể cả URL trực tiếp, tải file, xuất báo cáo, RPC, tác vụ nền); không dùng `sudo()` để bỏ qua ACL. Model mới dùng `erp_pos_student.group_student`, ACL và record rule riêng; không mở rộng ACL rộng bừa bãi trên model native. *(Chốt G0: quy định owner-only giữa hai user cùng group, quyền mở/chốt/bàn giao ca, và ngưỡng duyệt giảm giá / hoàn tiền / lệch tiền ca).*
- **Snapshot, version, chống lặp & giao dịch:** Mọi đề xuất/lần chạy gắn snapshot bất biến, business key, version và nguồn dữ liệu; khi đổi phiên bản (`v1` -> `v2`), đổi nguồn hoặc thu hồi quyền thì kết quả `v1` phải chuyển sang `expired`/`rejected`. Job và snapshot nằm cùng transaction (rollback không để job mồ côi); retry/callback/RPC trùng business key không tạo trùng chứng từ, tiền hoặc xuất kho; mất mạng/timeout/chưa rõ kết quả giữ trạng thái cần đối soát. *(Chốt G0: quy tắc xử lý xung đột khi hai người cùng thao tác một hồ sơ).*
- **Tạm ngưng tính năng & rollback dữ liệu:** Tạm ngưng feature bằng cấu hình/quyền, không gỡ add-on để che tính năng. Tuyệt đối **không dùng `uninstall` làm cơ chế rollback dữ liệu**; tách rõ quy trình install, upgrade và migration dữ liệu cũ.
- **AI tự huấn luyện, vận hành nội bộ & fallback:** Cả `POS-AI-01` và `POS-AI-02` đều phải tự train/fine-tune và chạy nội bộ (đủ baseline, ablation, split chống leakage, đánh giá, >=30 ca tích hợp, >=20 lỗi phân tích); không gọi API cloud/bên thứ ba thay phần tự train, không dùng mock/prompt/fixture thay checkpoint hay end-to-end. Khi model lỗi/timeout/OOM hoặc không đủ căn cứ: chuyển `abstained`/`failed` có mã theo dõi; trên luồng giỏ hàng (`POS-MF-02`), timeout chỉ ẩn gợi ý và không ảnh hưởng thanh toán/đơn gốc; giá cuối cùng luôn do nghiệp vụ POS quyết định. *(Chốt G0: ngưỡng confidence/abstain, cutoff/horizon, danh sách >=2 điều kiện khó kết hợp cho từng task AI, và kịch bản/thiết bị kiểm thử offline).*

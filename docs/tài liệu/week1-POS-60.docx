# Đặc tả Tuần 1, Chính sách G0 & Tiêu chí Nghiệm thu (`POS-60`)

- **Repository:** `phongtc384502-hash/erp_pos_student` (nhánh `main`, hợp nhất từ PR #40, commit `0f6088d8dc93b7ac83f7835a920e4ea094d5b13a`)
- **Module / Add-on đích:** `custom_addons/erp_pos_student`
- **Sprint tham chiếu:** Sprint 1 (18/12–23/12/2026) — Phạm vi ticket `POS-61` đến `POS-67`

---

## 1. Chốt G0: Edition, Version, Dependencies, Native / Custom / AI

- **Version:** Odoo `19.0`
- **Edition:** Odoo `Community` (không phụ thuộc module Enterprise)
- **Dependencies (`depends`):** `base`, `point_of_sale` (bổ sung `web` nếu cần tùy biến assets Owl)
- **Phân định phạm vi:**
  - **Native (giữ nguyên lõi Odoo):** Luồng bán hàng POS gốc, phiên (`pos.session`), đơn hàng (`pos.order`), dòng đơn (`pos.order.line`), thanh toán/hoàn tiền, sản phẩm (`product.product`). Không sửa trực tiếp mã nguồn gốc của Odoo.
  - **Custom (trong `custom_addons/erp_pos_student`):** Model `erp.pos.ai.proposal`, `erp.pos.ai.run`, snapshot bất biến, kiểm soát version/xung đột, phân quyền (`group_student`, ACL, record rule, kiểm tra quyền server-side không dùng `sudo()` để lách quyền), luồng cài đặt/nâng cấp/di chuyển dữ liệu (không dùng `uninstall` để rollback).
  - **AI (chạy nội bộ / local):** Chạy qua job/pipeline nội bộ, **không gọi API cloud bên ngoài**. Mọi kết quả AI chỉ là đề xuất, bắt buộc qua cơ chế **fallback**, **giới hạn đề xuất/giá** và **luồng phê duyệt** trước khi áp dụng vào dữ liệu gốc.

---

## 2. Xác định Add-on: Kế thừa, Mở rộng & Ý tưởng Tích hợp AI

- **Đường dẫn add-on:** `custom_addons/erp_pos_student`
- **Kế thừa (`_inherit` / `inherit_id`):**
  - Model POS gốc (`pos.order`, `pos.order.line`, `pos.session`, hoặc `product.product` theo điểm gắn) để lưu tham chiếu đề xuất AI và liên kết snapshot bất biến.
  - View backend của `point_of_sale` qua `inherit_id` (và assets Owl nếu hiển thị gợi ý trên giao diện POS).
- **Mở rộng mới (custom models):**
  - `erp.pos.ai.proposal`: Lưu đề xuất AI, trạng thái duyệt, snapshot đầu vào bất biến, version/xử lý xung đột, giới hạn giá/đề xuất, người duyệt.
  - `erp.pos.ai.run`: Lưu lịch sử chạy job/pipeline nội bộ (thời điểm, trạng thái thành công/fallback, tham số đầu vào/đầu ra).
- **Ý tưởng tích hợp AI:**
  - Chạy tác vụ phân tích/gợi ý/tóm tắt nội bộ và ghi nhận vào `erp.pos.ai.run` & `erp.pos.ai.proposal`.
  - Yêu cầu phê duyệt trước khi áp dụng vào nghiệp vụ gốc.
  - Khi lỗi, quá hạn hoặc vượt giới hạn, tự động fallback về luồng thao tác gốc của Odoo.

---

## 3. Bảng Khung FR / MF / RQ / AC

| Mã | Loại | Mô tả ngắn gọn | Ticket | Tiêu chí nghiệm thu (AC) |
| :--- | :--- | :--- | :--- | :--- |
| **FR-01** | Functional | Quản lý add-on riêng `erp_pos_student` kế thừa POS native Odoo 19.0 | `POS-61` | Có bảng đối chiếu model/field/state/XML ID/Owl gốc; không sửa core Odoo. |
| **FR-02** | Functional | Khai báo & lưu trữ `erp.pos.ai.proposal`, `erp.pos.ai.run` | `POS-62` | Cài được add-on, tạo/đọc bản ghi đề xuất và lịch sử chạy nội bộ. |
| **MF-01** | Non-functional | Snapshot bất biến, kiểm soát version & xử lý xung đột, tính tiền/hoàn chuẩn xác | `POS-63` | Không ghi đè snapshot cũ; bắt được xung đột version; tính toán khớp luồng gốc. |
| **RQ-01** | Security | Phân quyền `group_student`, ACL, record rule | `POS-64` | Chặn truy cập trái phép ở server-side; không dùng `sudo()` để lách quyền. |
| **FR-03** | AI / Pipeline | Chạy job/pipeline AI nội bộ kèm fallback khi lỗi | `POS-65` | Chạy local không gọi API cloud; khi lỗi/vượt giới hạn thì fallback về luồng gốc. |
| **RQ-02** | Testing | Kiểm thử tự động bằng `TransactionCase` / `HttpCase` | `POS-66` | Test pass cho luồng chính, phân quyền, xung đột và fallback; không dùng mock thay end-to-end. |
| **MF-02** | Operations | Cài đặt, nâng cấp, di chuyển dữ liệu an toàn | `POS-67` | Upgrade không mất dữ liệu; không dùng `uninstall` để rollback. |

---

## 4. Quy tắc Fork & Pull Request (PR)

- Làm việc trên fork/nhánh riêng (`feat/...`), pull `main` mới nhất trước khi mở PR về `main`.
- Mỗi PR bắt buộc ghi rõ: **FR/MF/RQ**, **Nguồn** (ticket Jira / tài liệu / tham chiếu Odoo 19.0), **Diff** (tóm tắt thay đổi), **Kết quả kiểm tra** (log test / minh chứng chạy thực tế).

# Odoo POS AI Assistant

Dự án xây dựng tiện ích AI hỗ trợ quy trình Point of Sale (POS) trên Odoo.

## Cấu trúc repository

```text
.
├── docs/                       # Báo cáo và tài liệu theo tuần
│   ├── *week1*.docx            # Tài liệu tuần 1 hiện có (giữ nguyên)
│   └── week2-report-template.md
└── pos_ai_assistant/           # Addon Odoo
    ├── __manifest__.py
    ├── models/
    ├── security/
    ├── views/
    ├── static/src/js/
    └── tests/
```

> Các tài liệu tuần 1 trong `docs/` được giữ nguyên. Báo cáo tuần tiếp theo được tạo thành file riêng để không ghi đè lịch sử.

## Bắt đầu

1. Checkout nhánh `feature/odoo-pos-addon-skeleton`.
2. Đưa thư mục addon `pos_ai_assistant` vào một thư mục nằm trong `addons_path` của Odoo.
3. Khởi động Odoo, cập nhật danh sách Apps và tìm **POS AI Assistant**.
4. Cài addon trên môi trường phát triển; kiểm tra log và chạy test phù hợp với phiên bản Odoo đang dùng.

Ví dụ chạy test (điều chỉnh database và đường dẫn theo môi trường):

```bash
./odoo-bin -d <database> -u pos_ai_assistant --stop-after-init
./odoo-bin -d <database> --test-enable --test-tags /pos_ai_assistant --stop-after-init
```

## Quy tắc làm việc nhóm

- Không commit trực tiếp lên `main`; tạo nhánh theo chức năng hoặc Jira issue.
- Mỗi commit nên tham chiếu Jira, ví dụ: `POS-68: add proposal model`.
- Mở Pull Request từ nhánh tính năng vào `main`, mô tả thay đổi, cách kiểm thử và ảnh chụp nếu có giao diện.
- Không đưa mật khẩu, API key, token hoặc dữ liệu khách hàng thật lên GitHub.
- Giữ tài liệu mỗi tuần thành file riêng trong `docs/`.

## Trạng thái hiện tại

- Addon `pos_ai_assistant` mới là bộ khung khởi đầu, chưa được xác nhận cài đặt/chạy thành công trên môi trường Odoo thực tế.
- Cần kiểm tra tương thích manifest, asset bundle, XML view, ACL và record rules theo đúng phiên bản Odoo triển khai.
- Các luồng nghiệp vụ, tích hợp AI, xử lý xung đột dữ liệu và kiểm thử end-to-end cần được hoàn thiện trước khi dùng production.

## Tài liệu

- Báo cáo tuần 1: các file DOCX hiện có trong `docs/`.
- [Mẫu báo cáo tuần 2](docs/week2-report-template.md).

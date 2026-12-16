# Chạy Odoo 19 bằng Docker trên Windows

## Yêu cầu
- Windows 10/11.
- Docker Desktop đã cài và Engine đang chạy.
- Docker Compose hoạt động.

## Cài đặt lần đầu
Mở PowerShell tại thư mục gốc của repository:

1. Tạo file cấu hình riêng: Copy-Item .env.example .env
2. Mở file .env bằng Notepad: notepad .env
3. Thay POSTGRES_PASSWORD và ODOO_MASTER_PASSWORD bằng hai mật khẩu mạnh do nhóm tự đặt.
4. Lưu file. Không gửi file .env cho người khác và không commit file này lên Git.
5. Khởi động: docker compose up -d
6. Kiểm tra: docker compose ps
7. Mở http://localhost:8069 trên trình duyệt.

Ở màn hình tạo database của Odoo, nhập ODOO_MASTER_PASSWORD vào ô Master Password. Tự đặt tên database và tài khoản quản trị Odoo.

## Lệnh thường dùng
- Xem trạng thái: docker compose ps
- Xem log: docker compose logs -f odoo
- Dừng dịch vụ nhưng giữ dữ liệu: docker compose down
- Chạy lại: docker compose up -d
- Tải image mới: docker compose pull rồi docker compose up -d

CẢNH BÁO: Không chạy docker compose down -v nếu muốn giữ database và dữ liệu Odoo. Tham số -v xóa các Docker volumes.

## Thư mục mã nguồn
- addons/erp_pos_student/: module POS của nhóm.
- config/odoo.conf: cấu hình Odoo.
- docker-compose.yml: Odoo 19 và PostgreSQL.
- .env: mật khẩu riêng của máy, không đưa lên GitHub.

## Khi cập nhật code module
Sau khi cập nhật code trong addons/erp_pos_student/, chạy docker compose restart odoo.
Khi cần nâng cấp module đã cài, dùng Apps trong Odoo và chọn Upgrade. Không xóa volume để xử lý lỗi code.

# Hướng dẫn chạy Odoo 19 trên Windows

Tài liệu dành cho thành viên mới, sử dụng Docker Desktop và PowerShell.

## 1. Chuẩn bị

- Cài Docker Desktop và mở ứng dụng.
- Chờ Docker Desktop hiển thị trạng thái Engine running.
- Tải repository và giải nén thư mục dự án.
- Mở PowerShell tại thư mục có file `docker-compose.yml`.

## 2. Tạo file môi trường

Trong File Explorer, sao chép `.env.example` thành một file mới tên chính xác là `.env`.

Mở `.env` bằng Notepad. Giữ nguyên `POSTGRES_USER=odoo`, thay hai giá trị mẫu bằng hai mật khẩu riêng:
- `POSTGRES_PASSWORD`: mật khẩu PostgreSQL.
- `ODOO_MASTER_PASSWORD`: mật khẩu quản trị database của Odoo.

Không gửi các mật khẩu này qua chat và không commit file `.env` lên GitHub. Repository đã cấu hình bỏ qua file này.

## 3. Khởi động dịch vụ

Chạy trong PowerShell, tại thư mục dự án:

```powershell
docker compose up -d
```

Lần đầu Docker cần tải image Odoo và PostgreSQL nên có thể mất vài phút.

## 4. Kiểm tra trạng thái

```powershell
docker compose ps
```

Hai dịch vụ cần xuất hiện:
- `erp_pos_student_db` — PostgreSQL.
- `erp_pos_student_odoo` — Odoo.

Kiểm tra log Odoo nếu trang web chưa mở:

```powershell
docker compose logs odoo --tail 80
```

Kiểm tra log PostgreSQL:

```powershell
docker compose logs db --tail 50
```

## 5. Mở Odoo

Mở trình duyệt và truy cập:

`http://localhost:8069`

Ở màn hình tạo database:
- Master Password: nhập giá trị `ODOO_MASTER_PASSWORD) trong file `.env`.
- Database Name: đặt tên database, ví dụ `pos_student_dev`.
- Email và Password: tạo tài khoản quản trị Odoo để đăng nhập.
- Language: chọn ngôn ngữ mong muốn.
- Country: chọn quốc gia phù hợp.

Lưu ý: Master Password khác với mật khẩu đăng nhập tài khoản Odoo.

## 6. Nếu không truy cập được localhost:8069

Chạy lần lượt:

```powershell
docker compose ps
docker compose logs odoo --tail 80
docker compose logs db --tail 50
```

- Nếu dịch vụ Odoo không chạy, xem log để tìm lỗi cấu hình hoặc database.
- Nếu cổng 8069 đã được ứng dụng khác sử dụng, đóng ứng dụng đó rồi chạy lại.
- Đảm bảo Docker Desktop vẫn đang chạy.

Không tự ý xóa Docker volumes. Lệnh `docker compose down -v` có thể xóa dữ liệu database và filestore của môi trường local.

## 7. Các lệnh thường dùng

```powershell
# Khởi động
docker compose up -d

# Xem trạng thái
docker compose ps

# Xem log Odoo
docker compose logs -f odoo

# Dừng container nhưng giữ dữ liệu
docker compose down

# Khởi động lại
docker compose up -d
```

## 8. Add-on POS của nhóm

Mã nguồn module nằm tại:

`addons/erp_pos_student/`

Thư mục này được mount vào Odoo tại `/mnt/extra-addons`. Sau khi module được cập nhật, cần cập nhật danh sách Apps và upgrade module trong Odoo theo quy trình của nhóm.

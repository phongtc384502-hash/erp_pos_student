# ERP POS Student — Odoo 19

Dự án học tập xây dựng module mở rộng Point of Sale (POS) trên Odoo 19.

## Mục tiêu

Phát triển các nghiệp vụ POS và tích hợp với Inventory, Sales, Accounting; đồng thời thử nghiệm hai chức năng AI chạy local/offline.

## Chức năng trong phạm vi dự án

- Quản lý POS Session.
- Quản lý sản phẩm, giỏ hàng, giá và khuyến mãi.
- Thanh toán và chống ghi nhận thanh toán trùng.
- Trả hàng, hoàn tiền, chốt ca và đối soát tiền mặt.
- AI Product Recommendation (Top 5).
- AI Product Summary.
- Tích hợp Inventory, Sales và Accounting.
- Kiểm thử, bảo mật và tài liệu.

## Công nghệ

- Odoo 19
- Python, JavaScript, XML
- PostgreSQL
- Docker Desktop / Docker Compose
- GitHub và Jira

## Bắt đầu nhanh trên Windows

1. Cài và mở Docker Desktop.
2. Sao chép `.env.example` thành `.env`.
3. Thay hai mật khẩu mẫu trong `.env` bằng mật khẩu riêng.
4. Mở PowerShell tại thư mục có `docker-compose.yml`.
5. Chạy:

   ```powershell
   docker compose up -d
   docker compose ps
   ```

6. Mở http://localhost:8069.

Hướng dẫn từng bước và xử lý lỗi: [docs/WINDOWS_SETUP.md](docs/WINDOWS_SETUP.md).

## Cấu trúc repository

```text
addons/
  erp_pos_student/     # Odoo custom add-on của nhóm
config/                # Cấu hình Odoo
docs/                  # Hướng dẫn và phân công
.github/               # Issue/PR templates và CI
docker-compose.yml
.env.example
```

## Quy trình nhóm

- Jira là nguồn chính thức cho Epic, Task, assignee và Sprint.
- GitHub Issues #3–#38 liên kết với Jira POS-24–POS-59.
- Tạo branch riêng cho mỗi task; không commit trực tiếp vào `main`.
- Tạo Pull Request, chờ ít nhất một người review và CI thành công trước khi merge.
- Chỉ dùng Squash merge.

Chi tiết: [docs/TEAM_WORKFLOW.md](docs/TEAM_WORKFLOW.md) và [docs/TASK_ASSIGNMENT.md](docs/TASK_ASSIGNMENT.md).

## Bảo mật

- Không commit file `.env`, mật khẩu, token hoặc dữ liệu cá nhân/khách hàng.
- Không dùng dữ liệu thật nhạy cảm trong môi trường phát triển.
- Không xóa Docker volumes nếu chưa sao lưu dữ liệu.

## Nhóm

- Nguyễn Thanh Liêm
- Huỳnh Thanh Ngân
- Tống Cao Phong
- Trần Thị Phương Thùy
- Thái Mạnh Tùng

## Trạng thái

Đây là dự án đang phát triển. Repository hiện chứa cấu hình môi trường, khung module, tài liệu và quy trình cộng tác; các nghiệp vụ POS sẽ được triển khai dần theo Jira.

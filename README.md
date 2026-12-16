# DỰ ÁN ERP POS STUDENT - ODOO 19

## 1. Giới thiệu
Dự án xây dựng module Point of Sale (POS) tùy chỉnh trên nền tảng Odoo 19.

## 2. Chức năng dự kiến
- Quản lý phiên bán hàng POS (POS Session).
- Quản lý sản phẩm và giỏ hàng.
- Xử lý thanh toán POS và ngăn thanh toán trùng.
- Xử lý trả hàng và hoàn tiền.
- Chốt ca và đối soát tiền mặt.
- AI gợi ý sản phẩm (AI Product Recommendation) chạy local/offline.
- AI tóm tắt thông tin sản phẩm (AI Product Summary) chạy local/offline.
- Tích hợp với Inventory, Sales và Accounting.

## 3. Công nghệ
- Odoo 19
- Python, JavaScript, XML
- PostgreSQL
- Docker Desktop và Docker Compose
- GitHub và Jira

## 4. Cấu trúc repository
- addons/erp_pos_student/: module POS tùy chỉnh của nhóm.
- config/odoo.conf: cấu hình Odoo.
- docker-compose.yml: chạy Odoo 19 và PostgreSQL.
- docs/: hướng dẫn Docker và quy trình đóng góp.
- .github/workflows/: kiểm tra tự động CI.

## 5. Khởi chạy nhanh trên Windows
Xem hướng dẫn đầy đủ tại [docs/DOCKER_SETUP.md](docs/DOCKER_SETUP.md).

Tóm tắt:
1. Cài và mở Docker Desktop.
2. Mở PowerShell tại thư mục repository.
3. Chạy Copy-Item .env.example .env.
4. Điền hai mật khẩu riêng trong file .env.
5. Chạy docker compose up -d.
6. Mở http://localhost:8069.

Không commit file .env lên GitHub.

## 6. Quy trình làm việc
- Jira là nơi quản lý task và Sprint chính thức.
- GitHub Issues được liên kết với Jira Tasks.
- Mỗi thành viên làm việc trên branch riêng; không commit trực tiếp lên main.
- Mọi thay đổi mã nguồn phải qua Pull Request.
- Ít nhất một thành viên khác review trước khi merge.
- Chỉ merge vào main khi PR đạt yêu cầu bảo vệ branch.

Chi tiết: [docs/CONTRIBUTING.md](docs/CONTRIBUTING.md).\n\n## 7. Phân công thành viên\nDanh sách 36 task và GitHub Issue tương ứng: [docs/TASK_ASSIGNMENT.md](docs/TASK_ASSIGNMENT.md).\n\n## 8. Nhóm phát triển\nPOS Development Team gồm 5 thành viên. Phân công công việc chính thức được quản lý trên Jira.

## 7. Nhóm phát triển
POS Development Team gồm 5 thành viên. Phân công công việc chính thức được quản lý trên Jira.

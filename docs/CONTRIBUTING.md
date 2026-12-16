# Quy trình làm việc GitHub của nhóm POS

## Nguyên tắc
- Jira là nơi quản lý phân công và Sprint chính thức.
- GitHub Issues liên kết với Jira Tasks để theo dõi phần code.
- Không commit trực tiếp lên main.
- Mỗi công việc làm trên branch riêng và mở Pull Request (PR).
- Ít nhất một thành viên khác review trước khi merge.
- Chỉ dùng Squash merge để lịch sử commit gọn.

## Đặt tên branch
- Feature: feature/POS-XX-short-description
- Bug fix: fix/POS-XX-short-description
- Tài liệu/cấu hình: chore/short-description

## Quy trình cho mỗi task
1. Mở Jira Task được giao và GitHub Issue tương ứng.
2. Tạo branch từ main (hoặc branch tích hợp đã được nhóm thống nhất).
3. Code đúng phạm vi task.
4. Chạy kiểm tra cần thiết trên máy.
5. Commit với mã Jira, ví dụ: POS-24: add POS session model.
6. Push branch lên GitHub.
7. Tạo PR vào main, dán liên kết Jira Task và GitHub Issue.
8. Nhờ thành viên khác review; sửa các góp ý.
9. Chỉ merge khi PR đạt yêu cầu bảo vệ branch.

## Quy tắc phối hợp
- Không tự ý sửa file của task người khác nếu chưa trao đổi.
- Nếu bị chặn, ghi rõ vấn đề vào Jira và báo nhóm.
- Không đưa mật khẩu, token, file .env, dữ liệu khách hàng hoặc database dump lên GitHub.

# Quy trình làm việc GitHub của nhóm POS

## Nguồn quản lý công việc

- Jira là nguồn chính thức cho Epic, Task, assignee và Sprint.
- GitHub Issues #3–#38 là bản theo dõi kỹ thuật tương ứng với Jira POS-24–POS-59.
- Không tự ý thay đổi phân công hoặc Sprint trên Jira.

## Quy trình cho mỗi task

1. Mở Jira Task được giao và GitHub Issue tương ứng.
2. Tạo branch từ `main`, đặt tên dễ hiểu, ví dụ `feat/POS-28-pos-payment`.
3. Chỉ sửa phần mã nguồn thuộc phạm vi task.
4. Chạy kiểm tra phù hợp trước khi đẩy code.
5. Commit với nội dung ngắn gọn, mô tả đúng thay đổi.
6. Push branch lên GitHub và tạo Pull Request vào `main`.
7. Ghi mã Jira và GitHub Issue trong mô tả PR, ví dụ `POS-28` và `Closes #7` nếu PR thực sự hoàn tất Issue đó.
8. Nhờ ít nhất một thành viên review. Sửa các góp ý và chờ phê duyệt.
9. Chỉ merge khi CI thành công, review đạt yêu cầu và các cuộc thảo luận đã được giải quyết.

## Quy tắc bảo vệ main

- Không commit trực tiếp vào `main`.
- PR cần ít nhất một approval.
- Approval cũ bị hủy hiệu lực nếu có commit mới.
- Người review cần xem commit mới nhất.
- Giải quyết tất cả conversation trước khi merge.
- Chỉ dùng Squash merge theo cấu hình repository.

## Phân công

Xem danh sách 36 task và GitHub Issue tương ứng tại [TASK_ASSIGNMENT.md](./TASK_ASSIGNMENT.md).

## An toàn

- Không commit `.env`, mật khẩu, token, khóa riêng hoặc dữ liệu khách hàng.
- Không đưa dữ liệu thật/nhạy cảm vào issue, log hoặc commit.
- Không merge PR của chính mình nếu chưa có review theo quy định.
- Không xóa database volume để xử lý lỗi nếu chưa sao lưu và chưa được nhóm thống nhất.

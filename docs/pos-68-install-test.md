# POS-68 – Khung addon Odoo 19 Community

## Phạm vi
Addon: pos_ai_assistant, đặt trong custom_addons (thư mục chứa addon của repository erp_pos_student). Không sửa core Odoo. Dependencies: point_of_sale, account, mail. Không cần dữ liệu demo để cài.

## Kiểm thử trên DB sạch
Dùng Odoo 19 Community và PostgreSQL, cấu hình addons_path gồm thư mục chứa pos_ai_assistant. Thay đường dẫn và tên DB cho đúng môi trường. Chỉ chạy trên DB thử nghiệm.

```bash
./odoo-bin -d pos68_test -i pos_ai_assistant --test-enable --test-tags /pos_ai_assistant --stop-after-init --logfile=pos68-install.log
./odoo-bin -d pos68_test -u pos_ai_assistant --stop-after-init --logfile=pos68-upgrade.log
```

Kiểm tra mã thoát, log ERROR/Traceback, trạng thái Installed và menu POS AI với tài khoản POS Manager. Kiểm tra quyền đọc của POS User, quyền tạo/sửa của POS Manager, giới hạn công ty và không có quyền xóa từ ACL addon. Quyền thực tế còn phụ thuộc các nhóm khác.

## Kết quả
Chưa chạy trên Odoo 19 trong quá trình tạo thay đổi. Người kiểm thử điền phiên bản, ngày, mã thoát, log và ảnh màn hình tại đây sau khi chạy. Không đưa mật khẩu hay dữ liệu khách hàng vào log công khai.

## Bàn giao
PR liên kết POS-68; cần review trước merge. Tài liệu tuần 1 không thay đổi.

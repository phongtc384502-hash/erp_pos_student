PHÂN TÍCH YÊU CẦU CHỨC NĂNG, PHI CHỨC NĂNG VÀ RÀNG BUỘC THIẾT KẾ
Phân hệ Bán hàng tại quầy (POS) — Đặc tả ERP.Core (Nền tảng Odoo 19.0)
Tài liệu này tổng hợp và phân tích chi tiết các yêu cầu chức năng (5 luồng nghiệp vụ cốt lõi và 2 luồng AI tự huấn luyện), các yêu cầu phi chức năng (tính dễ sử dụng, bảo mật, hiệu năng, tính tin cậy) cùng các ràng buộc thiết kế kỹ thuật dựa trên đặc tả POS thuộc ERP.Core.
1. Phân tích Yêu cầu Chức năng
Phạm vi chức năng bắt buộc gồm 5 luồng nghiệp vụ cốt lõi (POS-FR-01 – POS-FR-05) và 2 luồng AI tự huấn luyện (POS-FR-06 – POS-FR-07), đi kèm hợp đồng dữ liệu/logic (POS-RQ-CORE-01..05) và các quy tắc nghiệp vụ chung.
A. Nhóm 5 luồng nghiệp vụ cốt lõi tại quầy
Mã FR	Luồng & Yêu cầu cốt lõi	Ràng buộc logic & Ngoại lệ trọng tâm (RQ-CORE & MF)	Tiêu chí chấp nhận
POS-FR-01
(POS-MF-01)	Mở ca và kiểm tra quầy: Ghi nhận người phụ trách, tiền đầu ca, thông tin bàn giao; kiểm tra phương thức thanh toán, bảng giá và kết nối.	Chống chồng ca trên cùng terminal; nếu đã có ca thì chuyển bàn giao theo quyền; thiếu cấu hình thanh toán phải cảnh báo trước khi bán.	POS-AC-01: Một quầy không có hai ca hoạt động trái chính sách; tài khoản thiếu quyền không mở két.
POS-FR-02
(POS-MF-02)	Lập giỏ hàng và áp dụng ưu đãi: Quét/tìm hàng, chọn số lượng/đơn vị, kiểm tra tồn & giá hiệu hành, áp ưu đãi, xin duyệt phần vượt quyền.	Tổng giá do server/service tính, không tin tổng từ client hay AI; cập nhật giỏ phải tính lại đúng version; không tự tạo SKU lạ; gợi ý AI trùng SKU không tự thêm.	POS-AC-02: Giá tính trên máy chủ khớp điều kiện ưu đãi đã phê duyệt.
POS-FR-03
(POS-MF-03)	Thu tiền và hoàn tất bán hàng: Chọn phương thức/số tiền, tạo yêu cầu thanh toán có tham chiếu duy nhất, xác nhận kết quả, xuất kho, lập hóa đơn/biên nhận.	Có cơ chế chống trùng (idempotency); timeout không đồng nghĩa thất bại (cần kiểm tra lại tham chiếu cũ); tiền đã thu nhưng kho lỗi phải giữ ở trạng thái cần đối soát.	POS-AC-03: Nhấn thanh toán hoặc nhận callback lặp không thu tiền hay xuất kho hai lần.
POS-FR-04
(POS-MF-04)	Trả hàng và hoàn tiền tại quầy: Tìm giao dịch gốc, kiểm tra phần còn được trả/thời hạn/chứng từ, xin duyệt hoàn, nhập lại/cách ly kho, ghi nhận hoàn tiền.	Tổng lượng và tiền hoàn không vượt phần đủ điều kiện của giao dịch gốc; xử lý an toàn khi có hai yêu cầu hoàn đồng thời hoặc dịch vụ hoàn chưa xác nhận (chờ hoàn).	POS-AC-04: Tổng lượng và tiền hoàn không vượt phần đã bán/đủ điều kiện.
POS-FR-05
(POS-MF-05)	Chốt ca và đối soát tiền: Ngừng nhận giao dịch mới, tổng hợp thu/chi theo phương thức, nhập tiền thực đếm, kiểm tra/ghi lý do chênh lệch, lưu báo cáo & bàn giao kế toán.	Chuyển vòng đời Chưa mở → Đang mở → Chờ chốt → Đã chốt; khóa snapshot ca sau khi chốt; chênh lệch vượt ngưỡng hoặc thanh toán chưa rõ kết quả cần kiểm soát/duyệt.	POS-AC-05: Không sửa trực tiếp giao dịch của ca đã chốt để che chênh lệch.
B. Nhóm 2 luồng AI tự huấn luyện gắn với nghiệp vụ quầy (POS-MF-02)
•	POS-FR-06 (POS-MF-06 / POS-AI-01 — Gợi ý bổ sung giỏ hàng tại quầy):
•	Đầu vào & Mục tiêu: Giỏ hiện tại theo thứ tự quét, lịch sử giỏ đã thanh toán, danh mục/chi nhánh (không cần danh tính khách); học từ sản phẩm mua tiếp/mua kèm trong giỏ hoàn tất, loại bỏ giỏ hủy khỏi mẫu dương.
•	Đầu ra & Tương tác: Đề xuất Top-5 item bổ sung, lý do tương quan giỏ, thời điểm dữ liệu giá, confidence/uncertainty hoặc trạng thái abstained khi thiếu căn cứ. Thu ngân chủ động chọn thêm; mọi áp dụng phải qua quyền, kiểm tra version, validator và xác nhận con người.
•	POS-FR-07 (POS-MF-07 / POS-AI-02 — Tóm tắt sản phẩm có ràng buộc số liệu tại quầy):
•	Đầu vào & Mục tiêu: Thông số SKU được duyệt, nguồn giá/khuyến mại/khả dụng có timestamp và câu hỏi tư vấn; huấn luyện bằng fine-tune/LoRA kết hợp kiểm soát schema, số liệu và nguồn (grounding).
•	Đầu ra & Tương tác: Trả về highlights, điều kiện áp dụng, nguồn cho từng claim và abstained khi không đủ căn cứ; không tự sinh giá hoặc tồn kho (giá cuối cùng luôn do nghiệp vụ POS quyết định).
2. Phân tích Yêu cầu Phi chức năng
Tính dễ sử dụng (Usability)
•	Hiển thị minh bạch trạng thái & ngữ cảnh: Giao diện phải thể hiện rõ đơn vị tính, múi giờ, điều kiện lọc, trạng thái hồ sơ/giao dịch và trạng thái tác vụ nền (chờ, đang chạy, hoàn tất, thất bại kèm mã tác vụ).
•	Thông báo lỗi có hướng dẫn hành động: Khi xảy ra lỗi hoặc cảnh báo (thiếu cấu hình thanh toán, hết hàng, dữ liệu xung đột, mất kết nối model), thông báo phải nêu rõ lý do và chỉ ra bước xử lý tiếp theo thay vì báo lỗi chung chung.
•	Hỗ trợ thao tác quầy không làm gián đoạn luồng chính: Gợi ý/tóm tắt AI hiển thị dữ liệu gốc, bằng chứng và mức độ chắc chắn để người dùng so sánh, chỉnh sửa hoặc từ chối kèm lý do; khi AI chậm hoặc lỗi thì ẩn gợi ý/báo lỗi phù hợp mà không chặn thu ngân bán hàng và thanh toán.
Bảo mật (Security)
•	Kiểm soát quyền tập trung phía máy chủ: Mọi thao tác đều phải kiểm tra quyền tại server (bao gồm mở trực tiếp đường dẫn/URL, tải file, xuất báo cáo, tác vụ nền và các bước gọi/áp dụng AI). Không cấp dồn toàn bộ quyền cho mọi tác nhân; áp dụng đúng phân tách Thu ngân, Quản lý cửa hàng, Khách hàng và phạm vi ca/điểm bán/công ty.
•	Quản trị tính năng & dữ liệu nhạy cảm: Tạm ngưng feature custom phải chặn thao tác mới theo cấu hình/quyền (không gỡ ứng dụng để che tính năng); thu hồi quyền hoặc đổi nguồn dữ liệu phải làm đề nghị AI cũ hết hiệu lực (expired).
•	An toàn truyền tải & bí mật: Bắt buộc dùng HTTPS/TLS khi triển khai; tuyệt đối không lộ mật khẩu, token, khóa tích hợp hay thông tin nhạy cảm trên giao diện hoặc file xuất.
Hiệu năng (Performance)
•	Mục tiêu phản hồi tham khảo: Tài liệu đặt mục tiêu tham khảo từ phiếu đăng ký là ít nhất 90% API thông thường hoàn tất trong ≤ 5 giây với 100 người dùng đồng thời trên cấu hình Odoo, cơ sở dữ liệu và tập dữ liệu đã chốt (lưu ý đây là mục tiêu tham khảo, chưa phải SLA cam kết chính thức).
•	Tách luồng cho tác vụ nặng: Các tác vụ dài như nhập/xuất hàng loạt, tạo báo cáo và suy luận/xử lý AI phải đưa vào hàng đợi/chạy nền khi vượt ngưỡng phản hồi thông thường, kèm mã theo dõi.
•	Tối ưu lọc ứng viên & chống nghẽn: Với gợi ý giỏ hàng, lọc ứng viên theo tồn kho/giá nên đặt ngoài model để tránh tính toán dư thừa; có cơ chế timeout, retry có kiểm soát và chống trùng lặp.
Tính tin cậy (Reliability)
•	Chống xử lý trùng lặp (Idempotency): Gửi lại cùng mã yêu cầu, nhấn thanh toán lặp hoặc nhận callback trùng không được tạo hai đơn, hai lần thu tiền, hai lần xuất kho hay vượt hạn mức hoàn trả.
•	An toàn đồng thời & tính nhất quán giao dịch: Kiểm tra phiên bản hồ sơ (version) khi chuyển trạng thái đã xác nhận để tránh ghi đè thay đổi đồng thời; xử lý các tình huống cạnh tranh (hai người cùng thao tác, hai lần hoàn đồng thời, chấp nhận gợi ý đồng thời) bằng khóa/transaction và kiểm soát xung đột.
•	Khả năng chịu lỗi & truy vết kiểm toán (Audit): Khi phân hệ phụ thuộc (Inventory, Sales/Invoicing, Accounting) hoặc model AI lỗi/mất kết nối, phải giữ hồ sơ ở trạng thái an toàn/đối soát được (không tự coi thanh toán chưa rõ kết quả là thành công và không bắt khách trả hàng tự động). Các hành động nhạy cảm và nhánh hủy/từ chối/điều chỉnh phải lưu người thao tác, thời điểm, trạng thái trước/sau, lý do và liên kết bản gốc.
3. Các Ràng buộc Thiết kế
•	1. Ràng buộc nền tảng & kiến trúc Odoo:
•	Triển khai trên nền tảng Odoo 19.0 với PostgreSQL, tuân thủ ORM/native API, kiểm thử cài đặt/nâng cấp, đa công ty/tiền tệ (company/currency), transaction, ACL/record rules/groups, view inheritance và job queue/cron phù hợp.
•	Không áp schema/migration của framework khác vào database Odoo; không tạo bản sao shadow cho chứng từ native; các field review riêng không thay thế state cốt lõi.
•	2. Ràng buộc phạm vi & nguồn chuẩn:
•	Tách bạch nghiệp vụ ERP với các yếu tố game/IoT hoặc stack ngoài phạm vi trong phiếu tham khảo; mọi quy tắc doanh nghiệp, ngưỡng lệch tiền, chính sách khuyến mại/hoàn trả, thiết bị và cổng thanh toán chưa rõ phải chốt ở G0 trước khi code.
•	Bán hàng offline đầy đủ và xử lý xung đột offline không nằm trong phạm vi mặc định trừ khi được chốt riêng.
•	3. Ràng buộc thiết kế AI & quy trình cổng kiểm soát (G0–G4):
•	Hai chức năng AI phải dùng model do nhóm tự huấn luyện/fine-tune chạy nội bộ (kèm checkpoint, checksum, hai baseline và ít nhất hai ablation), không thay thế bằng API thương mại bên ngoài hay dữ liệu giả/hardcode để nghiệm thu.
•	Chia dữ liệu chống rò rỉ (leakage) và đánh giá đủ nhóm ca khó (kèm kịch bản kết hợp ít nhất hai điều kiện khó cùng lúc) cũng như tối thiểu 30 ca tích hợp cho mỗi chức năng AI.
•	Mọi thay đổi và nghiệm thu phải bám sát các cổng kiểm soát G0–G4, có dữ liệu/kịch bản kiểm thử chạy lại được và ghi nhận rõ phần có sẵn, phần custom, phần tự huấn luyện trong tài liệu triển khai.

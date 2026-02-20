# 1. Q_PROPERTY
## Khái niệm:
``Q_PROPERTY`` là một Macro của Qt dùng để khai báo các thuộc tính (properties) trong một lớp C++. Mục đích chính của nó là để phơi bày (expose) các thành phần của C++ ra các hệ thống bên ngoài, quan trọng nhất là QML.

Khi bạn dùng ``Q_PROPERTY``, thuộc tính đó không còn là một biến bình thường mà trở thành một "Smart Property". Nó cho phép QML thực hiện Data Binding: Khi giá trị ở C++ thay đổi, giao diện QML sẽ tự động cập nhật mà bạn không cần viết thêm bất kỳ dòng code xử lý UI nào.
## Cú pháp:
```cpp
Q_PROPERTY(type name
           READ getFunction
           [WRITE setFunction]
           [NOTIFY signalName]
           [RESET resetFunction]
           [DESIGNABLE bool]
           [SCRIPTABLE bool]
           [STORED bool]
           [USER bool]
           [CONSTANT]
           [FINAL])
```
- type name: Kiểu dữ liệu và tên của thuộc tính (Ví dụ: int volume). Đây là cái tên mà bạn sẽ gọi trực tiếp trong QML.
- READ getFunction: Chỉ định hàm để lấy giá trị (Getter). Bắt buộc phải có.
- WRITE setFunction: Chỉ định hàm để thay đổi giá trị (Setter). Nếu không có, thuộc tính sẽ là "chỉ đọc" (read-only).
- NOTIFY signalName: Signal sẽ phát ra khi giá trị thay đổi. Đây là chìa khóa để QML tự động cập nhật giao diện mà không cần load lại.
- CONSTANT: Đánh dấu thuộc tính không bao giờ thay đổi (như ID thiết bị). Nếu có từ khóa này, bạn không được dùng NOTIFY hay WRITE.
- FINAL: Đánh dấu thuộc tính không được ghi đè ở các lớp con.
## Ví dụ: 
Trong file VolumeControl.h:
```cpp
class VolumeControl : public QObject {
    Q_OBJECT
    
    // Khai báo thuộc tính volume
    Q_PROPERTY(int volume READ getVolume WRITE setVolume NOTIFY volumeChanged)

public:
    // Getter
    int getVolume() const { return m_volume; }

    // Setter
    void setVolume(int newVolume) {
        if (m_volume == newVolume) return; // Tránh phát tín hiệu thừa
        m_volume = newVolume;
        emit volumeChanged(); // Thông báo cho QML biết để vẽ lại thanh trượt
    }

signals:
    void volumeChanged();

private:
    int m_volume = 50; // Giá trị khởi tạo
};
```
QML
```cpp
Slider {
    value: volumeCtrl.volume  // Tự động nhận giá trị từ READ
    onMoved: volumeCtrl.volume = value // Tự động gọi hàm WRITE
}

Text {
    text: "Volume: " + volumeCtrl.volume // Tự động cập nhật nhờ NOTIFY
}
```
# 2. Q_INVOKABLE
## Khái niệm:
```Q_INVOKABLE`` là một macro đặt trước một hàm thành viên (member function) của lớp C++. Nó giúp đăng ký hàm đó với hệ thống Meta-Object của Qt, từ đó cho phép bạn gọi trực tiếp hàm này từ phía QML như một hàm JavaScript thông thường.

Bình thường, QML chỉ có thể gọi được các hàm nằm trong phần ``public slots``:. Tuy nhiên, nếu bạn không muốn đặt hàm đó làm Slot (vì nó không cần kết nối với Signal nào), bạn sẽ dùng ``Q_INVOKABLE``.
## Cú pháp: 
Bạn chỉ cần đặt macro này ngay trước kiểu trả về của hàm trong file header (.h hoặc .hpp).

Cú pháp: ``Q_INVOKABLE type functionName(parameters);``
## Ví dụ:
Trong file MusicPlayer.h:

```cpp
class MusicPlayer : public QObject {
    Q_OBJECT
public:
    // Dùng Q_INVOKABLE để QML có thể gọi hàm này
    Q_INVOKABLE void playById(int id);
    Q_INVOKABLE bool removeSong(int id);
    Q_INVOKABLE QString getStoragePath();
};
```
Trong file main.qml:
```cpp
Button {
    text: "Play Song #1"
    onClicked: {
        // Gọi trực tiếp hàm C++ như JavaScript
        myPlayer.playById(1) 
    }
}

Button {
    text: "Delete"
    onClicked: {
        // Có thể nhận giá trị trả về từ C++
        let success = myPlayer.removeSong(10)
        if (success) console.log("Song deleted!")
    }
}
```
# 3. QVariantList
## Khái niệm:
QVariantList thực chất là một cách viết ngắn gọn của QList<QVariant>.

- QVariant: Là một kiểu dữ liệu "vạn năng" trong Qt, có thể chứa gần như mọi thứ (int, QString, bool, thậm chí là một Object).
- QVariantList: Là một mảng chứa các phần tử vạn năng đó.
## Cú pháp:
Trong file MusicPlayer.h:
```cpp
#include <QVariantList>

class MusicPlayer : public QObject {
    Q_OBJECT
public:
    // Dùng Q_INVOKABLE để QML gọi và lấy danh sách về
    Q_INVOKABLE QVariantList getQueueTitles();
};
```
Trong file MusicPlayer.cpp:
```cpp
QVariantList MusicPlayer::getQueueTitles() {
    QVariantList titles;
    
    // Giả sử bạn có một vector<Song> trong backend
    for (const auto& song : playbackQueue.getList()) {
        // Chuyển string thành QString rồi bỏ vào QVariantList
        titles.append(QString::fromStdString(song.title));
    }
    
    return titles;
}
```
QML
```cpp
ListView {
    width: 200; height: 400
    // Gọi hàm C++ để lấy mảng về làm Model
    model: myPlayer.getQueueTitles()
    
    delegate: Text {
        // 'modelData' là từ khóa mặc định để lấy giá trị từng phần tử trong mảng
        text: index + 1 + ". " + modelData
        color: "white"
    }
}
```
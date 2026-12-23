<div dir="rtl">

# طرفية st بالعربية

طرفية تعرض العربية كما تكتب: حروف متصلة، واتجاه من اليمين إلى اليسار، وتشكيل ظاهر. وتعمل مع الفارسية والأردية أيضا.

هذه نسخة معدلة من [st](https://st.suckless.org/)، الطرفية الصغيرة لنظام X11 من مشروع suckless.

</div>

![Arabic text in the original st, then with this version](images/before-after-text.png)

<div dir="rtl">

## ما الذي تغير

1. **الحروف متصلة**، ومنها «لا».
2. **الاتجاه صحيح**، والعربية المختلطة بالإنجليزية تتبع ترتيب يونيكود المعروف.
3. **التشكيل ظاهر** فوق الحروف وتحتها، وكانت st تحذفه.
4. **المؤشر والتحديد بالفأرة** يقعان على الحرف الصحيح، والنسخ يعطي النص الأصلي بتشكيله.
5. **الجداول وأقسام tmux** تبقى في أماكنها.

## التثبيت

تحتاج ما تحتاجه st، ومعه مكتبة FriBidi. على آرتش:

</div>

```sh
sudo pacman -S --needed base-devel git libxft fribidi gnu-free-fonts
git clone https://github.com/bilarabiya/st-arabic
cd st-arabic
make
./st
```

<div dir="rtl">

لتثبيتها في النظام: `sudo make install`.

إن كانت لديك إعداداتك الخاصة لـ st فانقلها إلى الملف `config.h` ثم أعد البناء.

## الخط

يحدد `arabicfont` في `config.h` قائمة خطوط، ويستعمل أول خط مثبت منها: [كوكب مونو](https://github.com/aiaf/kawkab-mono) ثم FreeMono. الصور هنا بخط كوكب مونو. ويضبط حجم الخط العربي وحده ليناسب خطك الأساسي، ويثخن إذا كان الحجم أصغر من 20 بكسل لأن الخطوط الرفيعة تبهت. يغير `arabicthicken` هذا الحد، والصفر يوقفه.

## Vim و Neovim

يعملان دون أي إعداد. كلاهما يرسل الحروف موصولة بطريقته، فتعيدها الطرفية إلى أصلها ثم تصلها كما ينبغي.

</div>

![tmux and Vim in the original st, then with this version](images/before-after-tmux.png)

<div dir="rtl">

## كيف تتصرف

1. السطر الذي يبدأ بالعربية ينتقل إلى يمين النافذة. اجعل `bidialign` صفرا في `config.h` ليبقى على اليسار. ولا تنتقل الأسطر في البرامج التي تملأ الشاشة.
2. خطوط الجداول، وعلامة `|` بين مسافتين، وثلاث مسافات فأكثر: كلها تفصل بين الأعمدة، ويرتب كل عمود وحده.
3. الاختصار Ctrl+Shift+B يوقف ترتيب العربية ويعيده.

## ما لا يعمل بعد

1. الأعمدة التي تفصلها مسافة أو مسافتان تقرأ كأنها جملة واحدة.
2. اسم مثل `ملف.txt` داخل جملة عربية يظهر هكذا: `txt.ملف`، ويظهر صحيحا إذا كان وحده.
3. الكلمة المقطوعة عند حافة النافذة تبقى حروفها موصولة، إلا إذا كان البرنامج يقسم الأسطر بنفسه، كأقسام tmux المتجاورة.
4. البرنامج الذي يرسم الجملة على أجزاء متفرقة قد تظهر فيه بترتيب خاطئ.
5. يحفظ كل حرف ثلاث علامات تشكيل على الأكثر.

إن رأيت نصا يظهر خطأ فافتح [بلاغا](https://github.com/bilarabiya/st-arabic/issues) وضع فيه النص نفسه وصورة له.

</div>

---

# st with Arabic

A terminal that shows Arabic the way it is written: joined letters, right to left, with visible diacritics. Persian and Urdu work too.

It is a modified version of [st](https://st.suckless.org/), the small X11 terminal from suckless.

## What is different

1. **Letters join**, including lam alef.
2. **Direction is right**, and Arabic mixed with English follows the standard Unicode order.
3. **Diacritics show** above and below the letters. The original drops them.
4. **The cursor and mouse selection** land on the right letter, and copying gives the original text with its diacritics.
5. **Tables and tmux panes** stay in place.

Text without Arabic is drawn as before.

## Install

It needs what st needs, and FriBidi. The commands above are for Arch. On Debian or Ubuntu:

```sh
sudo apt install build-essential git pkg-config libx11-dev libxft-dev libfribidi-dev fonts-freefont-otf
git clone https://github.com/bilarabiya/st-arabic
cd st-arabic
make
./st
```

`sudo make install` installs it. If you have your own st settings, move them into `config.h` and build again.

## Font

`arabicfont` in `config.h` is a list, and the first installed font is used: [Kawkab Mono](https://github.com/aiaf/kawkab-mono), then FreeMono. The pictures use Kawkab Mono. The Arabic font is resized to fit your main font, and thickened below 20 pixels, where thin strokes fade. `arabicthicken` changes that size, and 0 turns it off.

## Vim and Neovim

They work without any setting. Both send letters already joined in their own way, so the terminal turns them back into plain letters and joins them itself. Copying gives plain letters too. Turn the Arabic order off with Ctrl+Shift+B to copy exactly what a program sent.

## How it behaves

1. A line that starts with Arabic moves to the right side of the window. Set `bidialign` to 0 in `config.h` to keep it on the left. Lines never move in full screen programs.
2. Box drawing lines, a `|` with spaces around it, and three or more spaces separate columns. Each column is ordered alone.
3. Ctrl+Shift+B turns the Arabic order off and on. Programs can do the same with `ESC [ 8 l` and `ESC [ 8 h`.

## Known limits

1. Columns separated by only one or two spaces are read as one sentence.
2. A name like `ملف.txt` inside an Arabic sentence is shown as `txt.ملف`. On its own it is shown correctly.
3. A word cut at the edge of the window keeps its joined letters, except where a program splits the lines itself, such as side by side tmux panes.
4. A program that paints a sentence in separate places can still show it in the wrong order.
5. Each letter keeps up to three diacritics.

If some text looks wrong, open an [issue](https://github.com/bilarabiya/st-arabic/issues) with the text itself and a picture.

## Working on it

The line layout is in `bidi.c`, and `make test` checks it. `test/shared.c` lets the [shared Arabic terminal tests](https://github.com/bilarabiya/arabic-terminal-tests) grade it. The `arabic` branch holds the changes on top of the st history.

## License

MIT, the same as st. See [LICENSE](LICENSE). The original st notes are in [README](README).

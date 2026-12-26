<div align="center" dir="rtl">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="images/header-dark.png">
  <img alt="الطرفية" width="420" src="images/header-light.png">
</picture>

### طرفية تعرض العربية كما تُكتب

<p align="center" dir="rtl">
<a href="https://github.com/bilarabiya/st-arabic/releases/latest"><picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/version-dark.svg"><img alt="الإصدار" src="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/version-light.svg"></picture></a>
<a href="https://github.com/bilarabiya/st-arabic/actions/workflows/test.yml"><picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/tests-dark.svg"><img alt="الاختبارات" src="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/tests-light.svg"></picture></a>
<a href="https://github.com/bilarabiya/st-arabic/blob/arabic/LICENSE"><picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/license-dark.svg"><img alt="الرخصة" src="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/license-light.svg"></picture></a>
<a href="https://aur.archlinux.org/packages/st-arabic-git"><picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/aur-dark.svg"><img alt="AUR" src="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/aur-light.svg"></picture></a>
<a href="https://bilarabiya.github.io/projects/st-arabic/"><picture><source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/page-dark.svg"><img alt="الشرح في الموقع" src="https://raw.githubusercontent.com/bilarabiya/.github/main/badges/st-arabic/page-light.svg"></picture></a>
</p>


</div>

<div dir="rtl">

حروف متصلة، واتجاه من اليمين إلى اليسار، وتشكيل ظاهر. وتعمل مع الفارسية والأردية أيضا. وهي نسخة معدّلة من [st](https://st.suckless.org/)، الطرفية الصغيرة لنظام X11 من مشروع suckless.

</div>

<div align="center" dir="rtl">

<p align="center"><img alt="رسالة عربية مشكَّلة وجدول، متصلة ومرتّبة في الطرفية" src="images/demo.gif"></p>

</div>

<div dir="rtl">

## ما الذي تغير

1. **الحروف متصلة**، ومنها «لا».
2. **الاتجاه صحيح**، والعربية المختلطة بالإنجليزية تتبع ترتيب يونيكود المعروف.
3. **التشكيل ظاهر** فوق الحروف وتحتها، وكانت st تحذفه. وإذا ضاق السطر عن العلامة وُضعت في أقرب فراغ من حرفها.
4. **المؤشر والتحديد بالفأرة** يقعان على الحرف الصحيح، والنسخ يعطي النص الأصلي بتشكيله.
5. **الجداول وأقسام tmux** تبقى في أماكنها.

وما لا عربية فيه يُرسم كما كان.

## التثبيت

أسهل طريق هو [ضبط](https://github.com/bilarabiya/dabt). يضيفها جاهزة إلى قائمة البرامج، بجانب طرفيتك، ومعها خط كوكب مونو:

</div>

```sh
dabt add terminal
```

<div dir="rtl">

النسخة الجاهزة في [صفحة الإصدارات](https://github.com/bilarabiya/st-arabic/releases)، لأجهزة إنتل و AMD ذات 64 بت، وجُرّبت على آرتش ودبيان وأوبنتو وفيدورا. ويبنيها الملف `release/build.sh`.

### البناء من المصدر

تحتاج ما تحتاجه st، ومعه مكتبة FriBidi. على آرتش:

</div>

```sh
sudo pacman -S --needed base-devel git libxft fribidi gnu-free-fonts
```

<div dir="rtl">

على دبيان وأوبنتو:

</div>

```sh
sudo apt install build-essential git pkg-config libx11-dev libxft-dev libfribidi-dev fonts-freefont-otf
```

<div dir="rtl">

ثم:

</div>

```sh
git clone https://github.com/bilarabiya/st-arabic
cd st-arabic
make
./st
```

<div dir="rtl">

لتثبيتها في النظام: `sudo make install`. وإن كانت لديك إعداداتك الخاصة لـ st فانقلها إلى الملف `config.h` ثم أعد البناء.

## الخط

يحدد `arabicfont` في `config.h` قائمة خطوط، ويستعمل أول خط مثبَّت منها: [كوكب مونو](https://github.com/aiaf/kawkab-mono) ثم FreeMono. الصور هنا بخط كوكب مونو. ويُضبط حجم الخط العربي وحده ليناسب خطك الأساسي، ويُثخَّن إذا كان الحجم أصغر من 20 بكسل لأن الخطوط الرفيعة تبهت. يغير `arabicthicken` هذا الحد، والصفر يوقفه.

## Vim و Neovim

يعملان دون أي إعداد. كلاهما يرسل الحروف موصولة بطريقته، فتعيدها الطرفية إلى أصلها ثم تصلها كما ينبغي، والنسخ منهما يعطي حروفا عادية.

</div>

<div align="center" dir="rtl">

**قبل**

<img alt="tmux و Vim في st الأصلية" src="images/before-tmux.png">

**بعد**

<img alt="tmux و Vim في هذه النسخة" src="images/after-tmux.png">

</div>

<div dir="rtl">

## كيف تتصرف

1. السطر الذي يبدأ بالعربية ينتقل إلى يمين النافذة. اجعل `bidialign` صفرا في `config.h` ليبقى على اليسار. ولا تنتقل الأسطر في البرامج التي تملأ الشاشة.
2. خطوط الجداول، وعلامة `|` بين مسافتين، وثلاث مسافات فأكثر: كلها تفصل بين الأعمدة، ويرتب كل عمود وحده.
3. علامة الكتابة، مثل `>` و `$` و `❯` بعدها مسافة، تبقى في مكانها على اليسار، ومعها اسم المجلد قبلها، كما في `~ ❯` و fzf و Telescope.
4. الاختصار `Ctrl+Shift+B` يوقف ترتيب العربية ويعيده، ويفيد إن أردت نسخ ما أرسله البرنامج كما هو. وتستطيع البرامج ذلك بالرمزين `ESC [ 8 l` و `ESC [ 8 h`.
5. اختصارات `Alt` تعمل ولوحة المفاتيح على العربية، فلا تكتب حرفا بدل الاختصار.

## حدود معروفة

1. الأعمدة التي تفصلها مسافة أو مسافتان تُقرأ كأنها جملة واحدة.
2. اسم مثل <code dir="ltr">ملف.txt</code> داخل جملة عربية يظهر هكذا: <code dir="ltr">txt.ملف</code>، ويظهر صحيحا إذا كان وحده.
3. الكلمة المقطوعة عند حافة النافذة تبقى حروفها موصولة، إلا إذا كان البرنامج يقسم الأسطر بنفسه، كأقسام tmux المتجاورة.
4. البرنامج الذي يرسم الجملة على أجزاء متفرقة قد تظهر فيه بترتيب خاطئ.
5. يحفظ كل حرف ثلاث علامات تشكيل على الأكثر. وفي الخط الأصغر من 20 بكسل قد تلامس بعض الكسرات حروفها.
6. في فيدورا تترك الرموز التعبيرية الملونة مكانا فارغا.

إن رأيت نصا يظهر خطأ فافتح [بلاغا](https://github.com/bilarabiya/st-arabic/issues) وضع فيه النص نفسه وصورة له.

## للمطورين

ترتيب السطر في `bidi.c`، ويختبره `make test`. ويصل `test/shared.c` الطرفية [بالاختبارات المشتركة](https://github.com/bilarabiya/arabic-terminal-tests). والتغييرات كلها في الفرع `arabic` فوق تاريخ st. وملاحظات st الأصلية في [README](README).

</div>

<br>

<div align="center" dir="rtl">

جزء من [بالعربية](https://github.com/bilarabiya) · رخصة MIT

</div>

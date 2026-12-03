<a id="readme-top"></a>

<div align="center">
  <a href="README.md">English</a> &nbsp;|&nbsp; <b>العربية</b>
</div>

<!-- PROJECT SHIELDS -->
<div align="center">

  <a href="https://github.com/akram-vzx/ps3mio/stargazers">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://img.shields.io/github/stars/akram-vzx/ps3mio?style=for-the-badge&labelColor=0d1117&color=0e75b6">
      <img alt="Stars" src="https://img.shields.io/github/stars/akram-vzx/ps3mio?style=for-the-badge&labelColor=ffffff&color=0e75b6">
    </picture>
  </a>
  <a href="https://github.com/akram-vzx/ps3mio/network/members">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://img.shields.io/github/forks/akram-vzx/ps3mio?style=for-the-badge&labelColor=0d1117&color=6f42c1">
      <img alt="Forks" src="https://img.shields.io/github/forks/akram-vzx/ps3mio?style=for-the-badge&labelColor=ffffff&color=6f42c1">
    </picture>
  </a>
  <a href="https://github.com/akram-vzx/ps3mio/releases">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2Fakram-vzx%2Fps3mio%2Fmain%2F.github%2Fbadges%2Fdownloads.json&style=for-the-badge&labelColor=0d1117&color=44bb00">
      <img alt="Downloads" src="https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2Fakram-vzx%2Fps3mio%2Fmain%2F.github%2Fbadges%2Fdownloads.json&style=for-the-badge&labelColor=ffffff&color=44bb00">
    </picture>
  </a>
  <a href="https://github.com/akram-vzx/ps3mio/blob/main/LICENSE">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://img.shields.io/github/license/akram-vzx/ps3mio?style=for-the-badge&labelColor=0d1117&color=e8743b">
      <img alt="License" src="https://img.shields.io/github/license/akram-vzx/ps3mio?style=for-the-badge&labelColor=ffffff&color=e8743b">
    </picture>
  </a>

</div>

<!-- PROJECT LOGO -->
<br />
<div align="center">
  <a href="https://github.com/akram-vzx/ps3mio">
    <img src="docs/images/logo.png" alt="ps3mio logo" width="200" height="200">
  </a>

  <h3 align="center">ps3mio</h3>

  <p align="center">
    Stremio على PlayStation 3 (وعلى أندرويد للتجربة).
    <br />
    <br />
    <a href="https://github.com/akram-vzx/ps3mio/actions">البناءات</a>
    &middot;
    <a href="https://github.com/akram-vzx/ps3mio/issues">الإبلاغ عن خطأ</a>
    &middot;
    <a href="https://github.com/akram-vzx/ps3mio/issues">طلب ميزة</a>
  </p>
</div>

<div dir="rtl">

## عن المشروع

[![لقطة من ps3mio][product-screenshot]](#عن-المشروع)

يجلب ps3mio تجربة Stremio إلى PlayStation 3. التطبيق مبني على محرك
[Movian](https://github.com/andoma/movian)، وهو خفيف بما يكفي لعتاد PS3 القديم. يوفّر Movian المشغل
(مع فك الفيديو بعتاد PS3) والتورنت والشبكة، أما كل ما تراه فهو Stremio:

* واجهة بنمط Stremio: Board وDiscover وLibrary وSearch وAddons وSettings
* تسجيل الدخول بحساب Stremio (برمز ربط أو بالبريد) واستخدام إضافاتك أنت
* متابعة المشاهدة، المواسم والحلقات، وقائمة روابط تعرض عدد الـ seeders وحجم الملف
* ترجمات من إضافاتك، بما فيها WebVTT
* شاشة تحميل بشعار العمل تمتلئ تدريجياً أثناء تعبئة الـ buffer

الواجهة ومنطق Stremio ودعم الإضافات كلها مدمجة داخل التطبيق، وتُطوَّر وتُبنى معاً كمشروع واحد.

### المبني به

* [Movian](https://github.com/andoma/movian) (المحرك)
* JavaScript
* GitHub Actions

## البدء

### البناءات

حزم PS3 تُنشر في **Releases**. أما APK الخاص بأندرويد فليس إصداراً: هو ملف ناتج (artifact) من workflow أندرويد في تبويب **Actions**.

| Workflow | الناتج | التشغيل |
|---|---|---|
| Engine - Android APK | `ps3mio-engine.apk` | تلقائي عند كل رفع يمس `engine/` |
| Engine - PS3 PKG | `ps3mio.pkg`، تُنشر كـ [Release](https://github.com/akram-vzx/ps3mio/releases) باسم الموجود في `engine/RELEASE` | تلقائي عند كل رفع يمس `engine/` (إصدار موجود مسبقاً لا يُمس) |

نسخة أندرويد هي نفس المحرك والمشغل والواجهة الموجودة في نسخة PS3، لذلك تُستخدم لتجربة التعديلات بسرعة.

### هيكل المشروع

* `engine/skin/`: واجهة ps3mio (شريط التنقل، Board، Discover، Library، صفحة العمل، شاشة التحميل)
* `engine/plugin/`: منطق Stremio المدمج (API، الإضافات، الإعدادات)
* `engine/ps3mio_patch.py`: يحوّل شجرة Movian إلى ps3mio
* `docs/`: ملاحظات التصميم

## خارطة الطريق

- [x] واجهة Stremio فوق محرك Movian
- [x] تسجيل الدخول بحساب Stremio ومزامنة الإضافات
- [x] ترجمات WebVTT من الإضافات
- [x] خط عربي وإنجليزي مع وصل الحروف العربية واتجاه الكتابة من اليمين لليسار
- [x] buffer بطول 10 ثوانٍ قبل بدء التشغيل وبعد كل انقطاع
- [x] تصميم المشغل وأيقوناته يطابق Stremio
- [x] خيارات الترجمة داخل المشغل: التأخير والحجم والأبيض أو الأصفر والحد الخارجي والظل
- [x] مفتاح تشغيل ملف الـ log في الإعدادات
- [x] لغات الترجمة المفضلة (من إعدادات التطبيق)
- [x] مؤشر دائري للـ buffering
- [x] Continue Watching مع شريط التقدم وعلامة صح على الحلقات المشاهدة
- [x] حواف مستديرة للبوسترات وللمربع المحدد
- [ ] التجربة على جهاز PS3 حقيقي

## الدعم

إن أفادك ps3mio يمكنك دعم تطويره:

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/Q8K02BPH43)

## تاريخ النجوم

</div>

<a href="https://star-history.com/#akram-vzx/ps3mio&Date">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://api.star-history.com/svg?repos=akram-vzx/ps3mio&type=Date&theme=dark" />
    <source media="(prefers-color-scheme: light)" srcset="https://api.star-history.com/svg?repos=akram-vzx/ps3mio&type=Date" />
    <img alt="Star History Chart" src="https://api.star-history.com/svg?repos=akram-vzx/ps3mio&type=Date" />
  </picture>
</a>

<div dir="rtl">

## الرخصة

Copyright (C) 2026 Akram AHED.

ps3mio برنامج حر، موزَّع برخصة GNU GPL v3.0 (راجع ملف [LICENSE](LICENSE)). وهو مبني على Movian الذي يستخدم GPL-3.0 أيضاً.

## شكر وتقدير

* [Movian](https://github.com/andoma/movian) لـ Andreas Öman والمساهمين
* [Stremio](https://www.stremio.com): الواجهة وبروتوكول الإضافات الذي يتبعه ps3mio
* [Best-README-Template](https://github.com/othneildrew/Best-README-Template)
* [Img Shields](https://shields.io) و[Star History](https://star-history.com)

<p align="left">(<a href="#readme-top">العودة للأعلى</a>)</p>

</div>

[product-screenshot]: docs/images/screenshot.png

<div dir="rtl">

# الگوریتم و شبه‌کد پروژه ElectroLab

این فایل شرح مسئله، محدودیت‌های ورودی، فرمول‌ها، شبه‌کد و فلوچارت پروژه تحلیلگر مدارهای مقاومتی جریان مستقیم (**ElectroLab**) را مشخص می‌کند.

---

## ۱. ورودی‌ها، خروجی‌ها و محدودیت‌های مسئله

برنامه یک منبع ولتاژ ایده‌آل DC و مجموعه‌ای از مقاومت‌ها را که همگی به صورت **سری** یا همگی به صورت **موازی** متصل هستند تحلیل می‌کند.

- **نوع اتصال (`mode`):** فقط کاراکتر `S` (سری) یا `P` (موازی).
- **ولتاژ منبع (`V`):** عدد اعشاری متناهی بین `0` تا `1,000,000` ولت (`V`).
- **تعداد مقاومت‌ها (`n`):** عدد صحیح بین `1` تا `1000`.
- **نام هر مقاومت (`name`):** رشته غیرتهی، بدون فاصله و یکتا (مثلاً `R1` و `R2`).
- **مقدار هر مقاومت (`R`):** عدد اعشاری متناهی بین `0.001` تا `10^12` اهم (`ohm`).
- **قالب فایل ذخیره (`circuit.txt`):** سطر اول به شکل `EL1 <mode> <V> <n>` و هر یک از `n` سطر بعدی به شکل `<name> <R>`.
- **خروجی تحلیل:** مقاومت معادل (`Req`)، جریان کل (`I`)، توان کل (`P`) و افت ولتاژ، جریان و توان هر مقاومت به‌صورت جداگانه.

**قواعد کنترلی مهم:**
- اگر در ساخت مدار جدید یا بارگذاری فایل خطایی رخ دهد، مدار معتبر قبلی نباید پاک شود.
- تحلیل یا ذخیره زمانی که هنوز مداری ساخته نشده، باید با پیام خطا رد شود.
- ورود گزینه `0` یا پایان جریان ورودی (`EOF`) برنامه را بدون خطا متوقف می‌کند.

---

## ۲. روابط محاسباتی

- **اتصال سری (`S`):**
  - مقاومت معادل: $R_{eq} = \sum_{k=1}^{n} R_k$
  - جریان و توان کل: $I = \frac{V}{R_{eq}}$ و $P = V \cdot I$
  - برای هر مقاومت: $I_k = I$، $V_k = I \cdot R_k$، $P_k = V_k \cdot I_k$
- **اتصال موازی (`P`):**
  - مقاومت معادل: $R_{eq} = \frac{1}{\sum_{k=1}^{n} \frac{1}{R_k}}$
  - جریان و توان کل: $I = \frac{V}{R_{eq}}$ و $P = V \cdot I$
  - برای هر مقاومت: $V_k = V$، $I_k = \frac{V}{R_k}$، $P_k = V_k \cdot I_k$

---

## ۳. شبه‌کد برنامه (Pseudocode)

### بخش اصلی (منو)

<div dir="ltr">

```text
ALGORITHM ElectroLab_Main
BEGIN
    hasCircuit <- FALSE
    currentCircuit <- EMPTY

    WHILE TRUE DO
        PRINT "1 New  2 Analyze  3 Save  4 Load  0 Exit"
        READ option

        IF end of input (EOF) THEN
            BREAK
        END IF

        IF input format is invalid THEN
            CLEAR input error and discard current line
            PRINT "Invalid input"
            CONTINUE
        END IF

        SWITCH option
            CASE 1:
                tempCircuit <- BuildCircuit()
                IF tempCircuit != INVALID THEN
                    currentCircuit <- tempCircuit
                    hasCircuit <- TRUE
                END IF

            CASE 2:
                IF hasCircuit == FALSE THEN
                    PRINT "Error: No valid circuit available"
                ELSE
                    report <- AnalyzeCircuit(currentCircuit)
                    PrintReport(report)
                END IF

            CASE 3:
                IF hasCircuit == FALSE THEN
                    PRINT "Error: Cannot save an empty circuit"
                ELSE
                    SaveCircuit(currentCircuit, "circuit.txt")
                END IF

            CASE 4:
                tempCircuit <- LoadCircuit("circuit.txt")
                IF tempCircuit != INVALID THEN
                    currentCircuit <- tempCircuit
                    hasCircuit <- TRUE
                    PRINT "Circuit loaded successfully"
                END IF

            CASE 0:
                BREAK

            DEFAULT:
                PRINT "Unknown option"
        END SWITCH
    END WHILE
END
```

</div>

### ساخت مدار جدید (`BuildCircuit`)

<div dir="ltr">

```text
FUNCTION BuildCircuit()
BEGIN
    READ mode
    IF read failed OR (mode != 'S' AND mode != 'P') THEN
        CLEAR input error and discard current line
        PRINT "Invalid connection type"
        RETURN INVALID
    END IF

    READ V
    IF read failed OR NOT isFinite(V) OR V < 0 OR V > 1e6 THEN
        CLEAR input error and discard current line
        PRINT "Invalid voltage"
        RETURN INVALID
    END IF

    READ n
    IF read failed OR n < 1 OR n > 1000 THEN
        CLEAR input error and discard current line
        PRINT "Invalid resistor count"
        RETURN INVALID
    END IF

    tempCircuit <- new Circuit(mode, V)
    usedNames <- EMPTY LIST

    FOR k <- 1 TO n DO
        READ name, R
        IF read failed THEN
            CLEAR input error and discard current line
            PRINT "Invalid component input"
            RETURN INVALID
        END IF

        IF name is empty OR name contains whitespace OR name IN usedNames THEN
            PRINT "Invalid or duplicate resistor name"
            RETURN INVALID
        END IF

        IF NOT isFinite(R) OR R < 0.001 OR R > 1e12 THEN
            PRINT "Invalid resistance value"
            RETURN INVALID
        END IF

        ADD name TO usedNames
        ADD Resistor(name, R) TO tempCircuit
    END FOR

    RETURN tempCircuit
END
```

</div>

### تحلیل مدار (`AnalyzeCircuit`)

<div dir="ltr">

```text
FUNCTION AnalyzeCircuit(circuit)
BEGIN
    IF circuit.resistors is empty THEN
        THROW Error("Empty circuit")
    END IF

    report.parts <- EMPTY LIST

    IF circuit.mode == 'S' THEN
        Req <- 0.0
        FOR EACH r IN circuit.resistors DO
            Req <- Req + r.ohms
        END FOR

        I <- circuit.voltage / Req
        P <- circuit.voltage * I

        FOR EACH r IN circuit.resistors DO
            Ik <- I
            Vk <- I * r.ohms
            Pk <- Vk * Ik
            ADD (r.name, Vk, Ik, Pk) TO report.parts
        END FOR
    ELSE
        // Parallel connection ('P')
        invSum <- 0.0
        FOR EACH r IN circuit.resistors DO
            invSum <- invSum + (1.0 / r.ohms)
        END FOR

        Req <- 1.0 / invSum
        I <- circuit.voltage / Req
        P <- circuit.voltage * I

        FOR EACH r IN circuit.resistors DO
            Vk <- circuit.voltage
            Ik <- circuit.voltage / r.ohms
            Pk <- Vk * Ik
            ADD (r.name, Vk, Ik, Pk) TO report.parts
        END FOR
    END IF

    report.Req <- Req
    report.I <- I
    report.P <- P
    RETURN report
END
```

</div>

### ذخیره مدار در فایل (`SaveCircuit`)

<div dir="ltr">

```text
FUNCTION SaveCircuit(circuit, filename)
BEGIN
    OPEN file(filename) FOR WRITING
    IF file failed to open THEN
        PRINT "Error: Cannot open file for writing"
        RETURN
    END IF

    WRITE "EL1 ", circuit.mode, " ", circuit.voltage, " ", LENGTH(circuit.resistors), NEWLINE
    FOR EACH r IN circuit.resistors DO
        WRITE r.name, " ", r.ohms, NEWLINE
    END FOR

    CLOSE file
    IF write failed THEN
        PRINT "Error: Failed while writing to file"
    ELSE
        PRINT "Circuit saved successfully"
    END IF
END
```

</div>

### بارگذاری مدار از فایل (`LoadCircuit`)

<div dir="ltr">

```text
FUNCTION LoadCircuit(filename)
BEGIN
    OPEN file(filename) FOR READING
    IF file failed to open THEN
        PRINT "Error: File not found or unreadable"
        RETURN INVALID
    END IF

    READ header, mode, V, n
    IF read failed OR header != "EL1" OR (mode != 'S' AND mode != 'P')
       OR NOT isFinite(V) OR V < 0 OR V > 1e6
       OR n < 1 OR n > 1000 THEN
        CLOSE file
        PRINT "Error: Invalid file header"
        RETURN INVALID
    END IF

    tempCircuit <- new Circuit(mode, V)
    usedNames <- EMPTY LIST

    FOR k <- 1 TO n DO
        READ name, R
        IF read failed OR name is empty OR name IN usedNames
           OR NOT isFinite(R) OR R < 0.001 OR R > 1e12 THEN
            CLOSE file
            PRINT "Error: Invalid resistor data in file"
            RETURN INVALID
        END IF

        ADD name TO usedNames
        ADD Resistor(name, R) TO tempCircuit
    END FOR

    IF extra unread data exists in file THEN
        CLOSE file
        PRINT "Error: Unexpected extra data in file"
        RETURN INVALID
    END IF

    CLOSE file
    RETURN tempCircuit
END
```

</div>

---

## ۴. فلوچارت پروژه

![فلوچارت پروژه ElectroLab](flowchart.png)

</div>
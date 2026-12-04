# Атмосфера: ЛР 6, часть 2 (C#)

Перегрузка методов и операторов, обобщённые методы с ограничением `INumber<T>`, обобщённый класс `AlertCatalog<T>`.

Нужен .NET SDK 7 или новее (для `INumber<T>`). Если `dotnet --version` показывает не 8.x, поменяйте `TargetFramework` в `Atmosphere.csproj` на свою версию (например, `net9.0`).

Сборка и запуск из корня репозитория:

```
dotnet build csharp
dotnet run --project csharp
```

Если в консоли Windows вместо русских букв вопросительные знаки, выполните `chcp 65001`.

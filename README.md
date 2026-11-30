# 🔐 Cofre Digital com Arduino (Digital Safe)

Projeto desenvolvido como Situação de Aprendizagem (S.A.)** para o curso de [Técnico em Desenvolvimento de Sistemas - SENAI]. 

O sistema consiste em um protótipo de cofre eletrônico controlado por microcontrolador Arduino, contando com interface em display LCD I2C, entrada de senha mascarada via teclado matricial, trava eletromecânica via servo motor e sistema de alarme sonoro/visual contra tentativas não autorizadas.

---

## 📋 Funcionalidades

- **Autenticação por PIN (4 dígitos):** Validação de senha numérica com mascaramento visual (`*`) no display LCD.
- **Trava Automática Temporizada:** Ao inserir a senha correta (`1234`), o servo motor destranca o cofre (ângulo `80°`) por **4 segundos** e retorna automaticamente à posição de travamento (`0°`).
- **Sistema Anti-Intrusão (Alarme):** Após **3 tentativas consecutivas incorretas**, o sistema aciona uma sirene bitonal no buzzer, mantém o LED vermelho aceso e bloqueia novas tentativas por **5 segundos**.
- **Feedback Audiovisual Completo:**
  - *Tecla pressionada:* Bipe curto de confirmação (`1000 Hz`).
  - *Acesso Liberado:* Mensagem `ACCESS GRANTED`, LED verde aceso e melodia dupla ascendente.
  - *Senha Incorreta:* Mensagem `WRONG PIN!`, LED vermelho aceso e tom grave de erro (`400 Hz`).
- **Teclas de Função:** Suporte para limpeza de dígitos inseridos (`*`) e confirmação/envio da senha (`#`).

---

## 🛠️ Componentes Utilizados (Hardware)

| Quantidade | Componente | Descrição / Função |
| :---: | :--- | :--- |
| 1 | Arduino Uno (ou Nano/Mega) | Microcontrolador principal do sistema |
| 1 | Teclado Matricial 4x4 *(compatível com 4x3)* | Entrada de dados (dígitos `0-9`, `*` e `#`) |
| 1 | Display LCD 16x2 com Módulo I2C | Exibição de status e feedback (Endereço `0x27`) |
| 1 | Micro Servo Motor SG90 | Atuador mecânico da tranca (`0°` travado / `80°` aberto) |
| 2 | LEDs (Verde e Vermelho) | Indicadores visuais de acesso liberado e negado/alarme |
| 1 | Buzzer Passivo | Emissão de bipes, alertas de erro e sirene bitonal |
| 2 | Resistores de 1KΩ | Limitação de corrente para os LEDs |
| - | Jumpers e Protoboard | Conexões e montagem do circuito |

---

## 🔌 Esquema de Ligação (Pinagem)

Abaixo está o mapeamento exato dos pinos definidos no firmware:

### Teclado Matricial
* **Linhas (R1, R2, R3, R4):** Pinos Digitais `D2, D3, D4, D5`
* **Colunas (C1, C2, C3, C4):** Pinos Digitais `D6, D7, D8` e Pino Analógico `A1`
  > **Nota:** O código está mapeado para um teclado 4x4 (ignorando as letras `A-D` na lógica). Caso utilize um teclado **4x3** na montagem física, basta deixar o pino `A1` desconectado.

### Atuadores, Sensores e Indicadores
* **Servo Motor (Sinal):** Pino Digital `D9` (PWM)
* **LED Verde (Acesso Liberado):** Pino Digital `D10`
* **LED Vermelho (Erro / Alarme):** Pino Digital `D11`
* **Buzzer:** Pino Digital `D12`
* **Display LCD 16x2 (I2C):** `SDA -> A4` | `SCL -> A5` | `VCC -> 5V` | `GND -> GND`

---

## 💻 Bibliotecas Necessárias (Software)

Para compilar o projeto na **Arduino IDE**, certifique-se de ter as seguintes bibliotecas instaladas:

1. **`Keypad`** (por Mark Stanley, Alexander Brevig) — Leitura da matriz de teclas.
2. **`LiquidCrystal_I2C`** (por Frank de Brabander) — Comunicação I2C com o display 16x2.
3. **`Servo`** *(Nativa da Arduino IDE)* — Controle de posicionamento angular do servo motor.
4. **`Wire`** *(Nativa da Arduino IDE)* — Comunicação serial I2C.

---

## 🚀 Como Executar o Projeto

1. **Montagem:** Conecte os componentes na protoboard seguindo rigorosamente a tabela de pinagem acima.
2. **Download:** Clone este repositório ou baixe o arquivo `.ino`:
   ```bash
   git clone https://github.com/vito0o0/Projeto_SA_Cofre.git
   ```
3. **Configuração:** Abra o código na Arduino IDE. Caso deseje alterar a senha padrão (`1234`), edite a constante na linha 41:
   ```cpp
   const String CORRECT_PIN = "1234";
   ```
4. **Upload:** Conecte a placa Arduino via USB, selecione a placa e a porta COM correspondente e clique em **Carregar**.

---

## 🎮 Guia de Operação

1. **Tela Inicial:** Ao energizar o circuito, o servo posiciona a tranca em `0°` e o display exibe `DIGITAL SAFE` / `PIN: `.
2. **Digitação:** Insira os **4 dígitos** numéricos da senha. Cada número aparecerá mascarado como `*` na tela.
3. **Correção:** Caso erre algum dígito antes de confirmar, pressione **`*`** para limpar a entrada e voltar à tela inicial.
4. **Confirmação:** Pressione **`#`** para validar:
   - **Senha Correta:** O cofre destranca por 4 segundos e volta a trancar automaticamente.
   - **Senha Incorreta:** Exibe aviso de erro por 1,5 segundo. Na **3ª falha consecutiva**, dispara o alarme sonoro e visual por 5 segundos.

---

## 👥 Autores

* **[Diego Marx Silvera/Vitor Edson Pereira]** - *Desenvolvimento do firmware e montagem* - [Link do GitHub](https://github.com/vito0o0/Projeto_SA_Cofre.git)
* **[Diego Marx Silvera/Vitor Edson Pereira]** - *Documentação - [Link do GitHub](https://github.com/vito0o0/Projeto_SA_Cofre.git)
* **[Diego Marx Silvera/Vitor Edson Pereira]** - *Estrutura física e esquemático - [Link do GitHub](https://github.com/vito0o0/Projeto_SA_Cofre.git)

---

## 📄 Licença

Este projeto foi desenvolvido exclusivamente para fins educacionais como requisito de Situação de Aprendizagem.

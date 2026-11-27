using System;
using System.Drawing;
using System.Threading;
using System.Windows.Forms;

namespace WindowsFormsApplication22
{
    public partial class Form1 : Form
    {
        private Thread ballThread;
        private bool gameRunning = false;
        private int ballSpeedX = 3;
        private int ballSpeedY = 3;
        private int paddleSpeed = 15;
        private int score = 0;
        private int lives = 3;
        private Random random = new Random();
        private int gameWidth = 600;
        private int gameHeight = 400;

        // Colores para el juego
        private Color[] ballColors = { Color.Red, Color.Blue, Color.Green, Color.Purple, Color.Orange, Color.Cyan };
        private Color backgroundColor = Color.FromArgb(15, 15, 40);
        private Color paddleColor = Color.FromArgb(0, 150, 255);
        private Color textColor = Color.FromArgb(255, 255, 200);

        public Form1()
        {
            InitializeComponent();
            this.SetStyle(ControlStyles.AllPaintingInWmPaint | ControlStyles.UserPaint | ControlStyles.DoubleBuffer, true);
            this.KeyPreview = true;
            this.DoubleBuffered = true;
        }

        private void MoveBall()
        {
            while (gameRunning)
            {
                this.Invoke((MethodInvoker)delegate
                {
                    // Mover la pelota
                    ballPanel.Left += ballSpeedX;
                    ballPanel.Top += ballSpeedY;

                    // Efecto visual: cambiar tamaño al moverse
                    int sizeVariation = (int)(Math.Sin(DateTime.Now.Millisecond * 0.01) * 3);
                    ballPanel.Size = new Size(20 + sizeVariation, 20 + sizeVariation);

                    // Colisiones con bordes laterales
                    if (ballPanel.Left <= 0 || ballPanel.Left + ballPanel.Width >= gamePanel.Width)
                    {
                        ballSpeedX = -ballSpeedX;
                        ChangeBallColor();
                        PlaySound("bounce");
                    }

                    // Colisión con techo
                    if (ballPanel.Top <= 0)
                    {
                        ballSpeedY = -ballSpeedY;
                        ChangeBallColor();
                        PlaySound("bounce");
                    }

                    // Colisión con el piso (pierde vida)
                    if (ballPanel.Top + ballPanel.Height >= gamePanel.Height)
                    {
                        lives--;
                        UpdateLivesDisplay();

                        if (lives <= 0)
                        {
                            gameRunning = false;
                            ballPanel.BackColor = Color.Gray;
                            MessageBox.Show($"¡Juego Terminado!\nPuntuación Final: {score}", "Ping-Pong Game",
                                MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
                            ResetGame();
                            return;
                        }
                        else
                        {
                            // Reiniciar pelota en posición central
                            ballPanel.Location = new Point(gamePanel.Width / 2 - 10, gamePanel.Height / 2 - 10);
                            ballSpeedX = 3 * (random.Next(0, 2) == 0 ? 1 : -1);
                            ballSpeedY = 3;
                            ballPanel.BackColor = Color.Yellow;
                        }
                    }

                    // Colisión con la paleta
                    if (ballPanel.Bounds.IntersectsWith(paddlePanel.Bounds))
                    {
                        // Calcular ángulo de rebote basado en dónde golpea la pelota
                        int hitPosition = ballPanel.Left + (ballPanel.Width / 2) - (paddlePanel.Left + paddlePanel.Width / 2);
                        ballSpeedX = hitPosition / 8;

                        if (ballSpeedX > 8) ballSpeedX = 8;
                        if (ballSpeedX < -8) ballSpeedX = -8;

                        ballSpeedY = -Math.Abs(ballSpeedY) - 1;

                        // Incrementar puntuación
                        score += 10;
                        UpdateScoreDisplay();

                        // Cambiar color de la pelota
                        ChangeBallColor();

                        // Cambiar color de la paleta temporalmente
                        paddlePanel.BackColor = Color.Lime;
                        Timer timer = new Timer();
                        timer.Interval = 100;
                        timer.Tick += (s, args) =>
                        {
                            paddlePanel.BackColor = paddleColor;
                            timer.Stop();
                            timer.Dispose();
                        };
                        timer.Start();

                        // Aumentar velocidad cada 100 puntos
                        if (score % 100 == 0)
                        {
                            ballSpeedX += Math.Sign(ballSpeedX);
                            ballSpeedY += Math.Sign(ballSpeedY);
                            ShowMessage("¡Velocidad aumentada!");
                        }

                        PlaySound("hit");
                    }
                });

                Thread.Sleep(16); // ≈60 FPS
            }
        }

        private void ChangeBallColor()
        {
            ballPanel.BackColor = ballColors[random.Next(ballColors.Length)];
        }

        private void PlaySound(string soundType)
        {
            // Podrías agregar sonidos reales aquí
            // Por ahora solo hace un beep
            if (soundType == "bounce")
                Console.Beep(500, 50);
            else if (soundType == "hit")
                Console.Beep(800, 50);
        }

        private void ShowMessage(string message)
        {
            messageLabel.Text = message;
            messageLabel.Visible = true;
            Timer timer = new Timer();
            timer.Interval = 1500;
            timer.Tick += (s, args) =>
            {
                messageLabel.Visible = false;
                timer.Stop();
                timer.Dispose();
            };
            timer.Start();
        }

        private void ResetGame()
        {
            ballPanel.Location = new Point(gamePanel.Width / 2 - 10, gamePanel.Height / 2 - 10);
            paddlePanel.Location = new Point(gamePanel.Width / 2 - 50, gamePanel.Height - 30);
            ballSpeedX = 3;
            ballSpeedY = 3;
            score = 0;
            lives = 3;
            UpdateScoreDisplay();
            UpdateLivesDisplay();
            ballPanel.BackColor = Color.Red;
            paddlePanel.BackColor = paddleColor;
            startBtn.Text = "Iniciar Juego";
            gameRunning = false;
            messageLabel.Visible = false;
        }

        private void UpdateScoreDisplay()
        {
            scoreLabel.Text = $"PUNTUACIÓN: {score}";
        }

        private void UpdateLivesDisplay()
        {
            livesLabel.Text = $"VIDAS: {lives}";
            // Mostrar corazones para vidas
            string hearts = "";
            for (int i = 0; i < lives; i++) hearts += "♥ ";
            heartsLabel.Text = hearts;
        }

        private void startBtn_Click(object sender, EventArgs e)
        {
            if (!gameRunning)
            {
                gameRunning = true;
                ResetGame();
                ballThread = new Thread(MoveBall);
                ballThread.IsBackground = true;
                ballThread.Start();
                startBtn.Text = "Pausar Juego";
                startBtn.BackColor = Color.Orange;
                ShowMessage("¡Comienza el juego!");
            }
            else
            {
                gameRunning = false;
                if (ballThread != null && ballThread.IsAlive)
                {
                    ballThread.Join(100);
                }
                startBtn.Text = "Continuar";
                startBtn.BackColor = Color.Green;
            }
        }

        private void restartBtn_Click(object sender, EventArgs e)
        {
            gameRunning = false;
            if (ballThread != null && ballThread.IsAlive)
            {
                ballThread.Join(100);
            }
            ResetGame();
        }

        private void Form1_KeyDown(object sender, KeyEventArgs e)
        {
            if (!gameRunning) return;

            switch (e.KeyCode)
            {
                case Keys.A:
                case Keys.Left:
                    if (paddlePanel.Left > 0)
                        paddlePanel.Left -= paddleSpeed;
                    break;

                case Keys.D:
                case Keys.Right:
                    if (paddlePanel.Left + paddlePanel.Width < gamePanel.Width)
                        paddlePanel.Left += paddleSpeed;
                    break;

                case Keys.Space:
                    // Pausa rápida
                    startBtn_Click(null, null);
                    break;
            }
        }

        private void Form1_FormClosing(object sender, FormClosingEventArgs e)
        {
            gameRunning = false;
            if (ballThread != null && ballThread.IsAlive)
            {
                ballThread.Join(500);
            }
        }

        private void Form1_Load(object sender, EventArgs e)
        {
            SetupGame();
        }

        private void SetupGame()
        {
            // Configurar panel de juego
            gamePanel.BackColor = backgroundColor;
            gamePanel.BorderStyle = BorderStyle.FixedSingle;
            gamePanel.Paint += GamePanel_Paint;

            // Configurar pelota
            ballPanel.BackColor = Color.Red;
            ballPanel.Size = new Size(20, 20);
            ballPanel.Location = new Point(gamePanel.Width / 2 - 10, gamePanel.Height / 2 - 10);

            // Configurar paleta
            paddlePanel.BackColor = paddleColor;
            paddlePanel.Size = new Size(100, 15);
            paddlePanel.Location = new Point(gamePanel.Width / 2 - 50, gamePanel.Height - 30);

            // Configurar botones
            startBtn.BackColor = Color.FromArgb(0, 192, 0);
            startBtn.ForeColor = Color.White;
            startBtn.FlatStyle = FlatStyle.Flat;
            startBtn.FlatAppearance.BorderSize = 0;
            startBtn.Font = new Font("Arial", 10, FontStyle.Bold);

            restartBtn.BackColor = Color.FromArgb(192, 0, 0);
            restartBtn.ForeColor = Color.White;
            restartBtn.FlatStyle = FlatStyle.Flat;
            restartBtn.FlatAppearance.BorderSize = 0;
            restartBtn.Font = new Font("Arial", 10, FontStyle.Bold);

            // Configurar etiquetas
            scoreLabel.ForeColor = textColor;
            scoreLabel.Font = new Font("Arial", 14, FontStyle.Bold);
            scoreLabel.BackColor = Color.Transparent;

            livesLabel.ForeColor = textColor;
            livesLabel.Font = new Font("Arial", 12, FontStyle.Bold);
            livesLabel.BackColor = Color.Transparent;

            heartsLabel.ForeColor = Color.Red;
            heartsLabel.Font = new Font("Arial", 16, FontStyle.Bold);
            heartsLabel.BackColor = Color.Transparent;

            titleLabel.ForeColor = Color.FromArgb(255, 215, 0);
            titleLabel.Font = new Font("Arial", 20, FontStyle.Bold);
            titleLabel.BackColor = Color.Transparent;

            messageLabel.ForeColor = Color.Yellow;
            messageLabel.Font = new Font("Arial", 12, FontStyle.Bold);
            messageLabel.BackColor = Color.Transparent;

            // Configurar controles
            controlsLabel.ForeColor = Color.Silver;
            controlsLabel.Font = new Font("Arial", 9, FontStyle.Regular);
            controlsLabel.BackColor = Color.Transparent;

            UpdateScoreDisplay();
            UpdateLivesDisplay();
        }

        private void GamePanel_Paint(object sender, PaintEventArgs e)
        {
            // Dibujar una cuadrícula de fondo
            using (Pen gridPen = new Pen(Color.FromArgb(30, 30, 60)))
            {
                for (int x = 0; x < gamePanel.Width; x += 20)
                {
                    e.Graphics.DrawLine(gridPen, x, 0, x, gamePanel.Height);
                }
                for (int y = 0; y < gamePanel.Height; y += 20)
                {
                    e.Graphics.DrawLine(gridPen, 0, y, gamePanel.Width, y);
                }
            }

            // Dibujar borde decorativo
            using (Pen borderPen = new Pen(Color.FromArgb(0, 150, 255), 3))
            {
                e.Graphics.DrawRectangle(borderPen, 0, 0, gamePanel.Width - 1, gamePanel.Height - 1);
            }
        }

        private void difficultyTrackBar_Scroll(object sender, EventArgs e)
        {
            paddleSpeed = 10 + difficultyTrackBar.Value * 2;
            speedLabel.Text = $"Velocidad Paleta: {paddleSpeed}";
        }

        private void gamePanel_MouseMove(object sender, MouseEventArgs e)
        {
            if (gameRunning && mouseControlCheckBox.Checked)
            {
                int paddleX = e.X - (paddlePanel.Width / 2);
                if (paddleX < 0) paddleX = 0;
                if (paddleX + paddlePanel.Width > gamePanel.Width)
                    paddleX = gamePanel.Width - paddlePanel.Width;
                paddlePanel.Left = paddleX;
            }
        }
    }
}
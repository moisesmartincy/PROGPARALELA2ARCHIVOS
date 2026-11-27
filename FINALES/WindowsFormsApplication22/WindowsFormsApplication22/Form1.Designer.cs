using System.Windows.Forms;

namespace WindowsFormsApplication22
{
    partial class Form1
    {
        private System.ComponentModel.IContainer components = null;
        private Panel gamePanel;
        private Panel ballPanel;
        private Panel paddlePanel;
        private Label scoreLabel;
        private Label livesLabel;
        private Label heartsLabel;
        private Label titleLabel;
        private Label messageLabel;
        private Label controlsLabel;
        private Button startBtn;
        private Button restartBtn;
        private TrackBar difficultyTrackBar;
        private Label speedLabel;
        private CheckBox mouseControlCheckBox;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        private void InitializeComponent()
        {
            this.gamePanel = new System.Windows.Forms.Panel();
            this.ballPanel = new System.Windows.Forms.Panel();
            this.paddlePanel = new System.Windows.Forms.Panel();
            this.scoreLabel = new System.Windows.Forms.Label();
            this.livesLabel = new System.Windows.Forms.Label();
            this.heartsLabel = new System.Windows.Forms.Label();
            this.titleLabel = new System.Windows.Forms.Label();
            this.messageLabel = new System.Windows.Forms.Label();
            this.controlsLabel = new System.Windows.Forms.Label();
            this.startBtn = new System.Windows.Forms.Button();
            this.restartBtn = new System.Windows.Forms.Button();
            this.difficultyTrackBar = new System.Windows.Forms.TrackBar();
            this.speedLabel = new System.Windows.Forms.Label();
            this.mouseControlCheckBox = new System.Windows.Forms.CheckBox();
            ((System.ComponentModel.ISupportInitialize)(this.difficultyTrackBar)).BeginInit();
            this.SuspendLayout();
            // 
            // gamePanel
            // 
            this.gamePanel.Location = new System.Drawing.Point(20, 20);
            this.gamePanel.Name = "gamePanel";
            this.gamePanel.Size = new System.Drawing.Size(600, 400);
            this.gamePanel.TabIndex = 0;
            this.gamePanel.MouseMove += new System.Windows.Forms.MouseEventHandler(this.gamePanel_MouseMove);
            // 
            // ballPanel
            // 
            this.ballPanel.BackColor = System.Drawing.Color.Red;
            this.ballPanel.Location = new System.Drawing.Point(290, 190);
            this.gamePanel.Controls.Add(this.ballPanel);
            this.ballPanel.Name = "ballPanel";
            this.ballPanel.Size = new System.Drawing.Size(20, 20);
            this.ballPanel.TabIndex = 1;
            // 
            // paddlePanel
            // 
            this.paddlePanel.BackColor = System.Drawing.Color.FromArgb(0, 150, 255);
            this.paddlePanel.Location = new System.Drawing.Point(250, 370);
            this.gamePanel.Controls.Add(this.paddlePanel);
            this.paddlePanel.Name = "paddlePanel";
            this.paddlePanel.Size = new System.Drawing.Size(100, 15);
            this.paddlePanel.TabIndex = 2;
            // 
            // scoreLabel
            // 
            this.scoreLabel.AutoSize = true;
            this.scoreLabel.Location = new System.Drawing.Point(640, 30);
            this.scoreLabel.Name = "scoreLabel";
            this.scoreLabel.Size = new System.Drawing.Size(90, 16);
            this.scoreLabel.TabIndex = 3;
            this.scoreLabel.Text = "PUNTUACIÓN: 0";
            // 
            // livesLabel
            // 
            this.livesLabel.AutoSize = true;
            this.livesLabel.Location = new System.Drawing.Point(640, 70);
            this.livesLabel.Name = "livesLabel";
            this.livesLabel.Size = new System.Drawing.Size(50, 16);
            this.livesLabel.TabIndex = 4;
            this.livesLabel.Text = "VIDAS: 3";
            // 
            // heartsLabel
            // 
            this.heartsLabel.AutoSize = true;
            this.heartsLabel.Location = new System.Drawing.Point(640, 100);
            this.heartsLabel.Name = "heartsLabel";
            this.heartsLabel.Size = new System.Drawing.Size(35, 16);
            this.heartsLabel.TabIndex = 5;
            this.heartsLabel.Text = "♥ ♥ ♥";
            // 
            // titleLabel
            // 
            this.titleLabel.AutoSize = true;
            this.titleLabel.Font = new System.Drawing.Font("Arial", 20F, System.Drawing.FontStyle.Bold);
            this.titleLabel.Location = new System.Drawing.Point(640, 150);
            this.titleLabel.Name = "titleLabel";
            this.titleLabel.Size = new System.Drawing.Size(175, 32);
            this.titleLabel.TabIndex = 6;
            this.titleLabel.Text = "PING-PONG";
            // 
            // messageLabel
            // 
            this.messageLabel.AutoSize = true;
            this.messageLabel.ForeColor = System.Drawing.Color.Yellow;
            this.messageLabel.Location = new System.Drawing.Point(640, 200);
            this.messageLabel.Name = "messageLabel";
            this.messageLabel.Size = new System.Drawing.Size(0, 16);
            this.messageLabel.TabIndex = 7;
            this.messageLabel.Visible = false;
            // 
            // controlsLabel
            // 
            this.controlsLabel.AutoSize = true;
            this.controlsLabel.Location = new System.Drawing.Point(640, 350);
            this.controlsLabel.Name = "controlsLabel";
            this.controlsLabel.Size = new System.Drawing.Size(160, 80);
            this.controlsLabel.TabIndex = 8;
            this.controlsLabel.Text = "CONTROLES:\r\nA / ← : Mover izquierda\r\nD / → : Mover derecha\r\nESPACIO : Pausa\r\nRATÓN : Activar/Desactivar";
            // 
            // startBtn
            // 
            this.startBtn.Location = new System.Drawing.Point(640, 250);
            this.startBtn.Name = "startBtn";
            this.startBtn.Size = new System.Drawing.Size(150, 40);
            this.startBtn.TabIndex = 9;
            this.startBtn.Text = "Iniciar Juego";
            this.startBtn.UseVisualStyleBackColor = true;
            this.startBtn.Click += new System.EventHandler(this.startBtn_Click);
            // 
            // restartBtn
            // 
            this.restartBtn.Location = new System.Drawing.Point(640, 300);
            this.restartBtn.Name = "restartBtn";
            this.restartBtn.Size = new System.Drawing.Size(150, 40);
            this.restartBtn.TabIndex = 10;
            this.restartBtn.Text = "Reiniciar Juego";
            this.restartBtn.UseVisualStyleBackColor = true;
            this.restartBtn.Click += new System.EventHandler(this.restartBtn_Click);
            // 
            // difficultyTrackBar
            // 
            this.difficultyTrackBar.Location = new System.Drawing.Point(640, 450);
            this.difficultyTrackBar.Maximum = 10;
            this.difficultyTrackBar.Minimum = 1;
            this.difficultyTrackBar.Name = "difficultyTrackBar";
            this.difficultyTrackBar.Size = new System.Drawing.Size(150, 56);
            this.difficultyTrackBar.TabIndex = 11;
            this.difficultyTrackBar.Value = 5;
            this.difficultyTrackBar.Scroll += new System.EventHandler(this.difficultyTrackBar_Scroll);
            // 
            // speedLabel
            // 
            this.speedLabel.AutoSize = true;
            this.speedLabel.Location = new System.Drawing.Point(640, 430);
            this.speedLabel.Name = "speedLabel";
            this.speedLabel.Size = new System.Drawing.Size(130, 16);
            this.speedLabel.TabIndex = 12;
            this.speedLabel.Text = "Velocidad Paleta: 20";
            // 
            // mouseControlCheckBox
            // 
            this.mouseControlCheckBox.AutoSize = true;
            this.mouseControlCheckBox.Location = new System.Drawing.Point(640, 500);
            this.mouseControlCheckBox.Name = "mouseControlCheckBox";
            this.mouseControlCheckBox.Size = new System.Drawing.Size(166, 20);
            this.mouseControlCheckBox.TabIndex = 13;
            this.mouseControlCheckBox.Text = "Control con Ratón (Click)";
            this.mouseControlCheckBox.UseVisualStyleBackColor = true;
            // 
            // Form1
            // 
            this.BackColor = System.Drawing.Color.FromArgb(25, 25, 50);
            this.ClientSize = new System.Drawing.Size(850, 550);
            this.Controls.Add(this.mouseControlCheckBox);
            this.Controls.Add(this.speedLabel);
            this.Controls.Add(this.difficultyTrackBar);
            this.Controls.Add(this.restartBtn);
            this.Controls.Add(this.startBtn);
            this.Controls.Add(this.controlsLabel);
            this.Controls.Add(this.messageLabel);
            this.Controls.Add(this.titleLabel);
            this.Controls.Add(this.heartsLabel);
            this.Controls.Add(this.livesLabel);
            this.Controls.Add(this.scoreLabel);
            this.Controls.Add(this.gamePanel);
            this.ForeColor = System.Drawing.Color.White;
            this.Name = "Form1";
            this.Text = "Ping-Pong Game con Threads";
            this.Load += new System.EventHandler(this.Form1_Load);
            this.KeyDown += new System.Windows.Forms.KeyEventHandler(this.Form1_KeyDown);
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form1_FormClosing);
            ((System.ComponentModel.ISupportInitialize)(this.difficultyTrackBar)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }
    }
}
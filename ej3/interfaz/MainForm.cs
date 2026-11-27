/*
 * Creado por SharpDevelop.
 * Usuario: ANDRES MAYDANA
 * Fecha: 8/10/2025
 * Hora: 01:18
 * 
 * Para cambiar esta plantilla use Herramientas | Opciones | Codificación | Editar Encabezados Estándar
 */
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace interfaz
{
	/// <summary>
	/// Description of MainForm.
	/// </summary>
	public partial class MainForm : Form
	{
		public MainForm()
		{
			//
			// The InitializeComponent() call is required for Windows Forms designer support.
			//
			InitializeComponent();
			
			//
			// TODO: Add constructor code after the InitializeComponent() call.
			//
		}
		
		void MainFormLoad(object sender, EventArgs e)
		{
			
		}
		int suma(int a, int b){
			return a + b;
		}
		int resta(int a, int b){
			return a - b;
		}
		int multiplicacion(int a, int b){
			return a * b;
		}
		double division(int a, int b){
			return (double)a / b;
		}
		
		void Button1Click(object sender, EventArgs e)
		{
			// para la suma
			int a, b;
			a = Convert.ToInt32(textBox1.Text);
			b = Convert.ToInt32(textBox2.Text);
			textBox3.Text = suma(a, b).ToString();
		}
		
		void Button2Click(object sender, EventArgs e)
		{
			int a, b;
			a = Convert.ToInt32(textBox1.Text);
			b = Convert.ToInt32(textBox2.Text);
			textBox3.Text = resta(a, b).ToString();
		}
		
		void Button3Click(object sender, EventArgs e)
		{
			int a, b;
			a = Convert.ToInt32(textBox1.Text);
			b = Convert.ToInt32(textBox2.Text);
			textBox3.Text = multiplicacion(a, b).ToString();
		}
		
		
		void Button4Click(object sender, EventArgs e)
		{
			int a, b;
			a = Convert.ToInt32(textBox1.Text);
			b = Convert.ToInt32(textBox2.Text);
			textBox3.Text = division(a, b).ToString();
		}
	}
}

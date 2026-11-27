/*
 * Creado por SharpDevelop.
 * Usuario: ANDRES MAYDANA
 * Fecha: 15/9/2025
 * Hora: 16:24
 * 
 * Para cambiar esta plantilla use Herramientas | Opciones | Codificación | Editar Encabezados Estándar
 */
using System;

namespace dat241
{
	class Program
	{
		public static void Main(string[] args)
		{
			int a, b, c;
			Console.WriteLine("Ejemplo: \n");
			Console.WriteLine("Introduce el valor de a: ");
			a = Convert.ToInt32(Console.ReadLine());
			
			Console.WriteLine("Introduce el valor de b: ");
			b = Convert.ToInt32(Console.ReadLine());
			
			c = a + b;
			Console.WriteLine("La suma es: " + c);
			Console.WriteLine("La suma mediante una funcion es: " + suma(5, 5).ToString());
			
				
			Console.ReadKey(true);
		}
		public static int suma (int a, int b){
			return a + b;
		}
	}
}
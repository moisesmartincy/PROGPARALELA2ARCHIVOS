/*
 * Creado por SharpDevelop.
 * Usuario: ANDRES MAYDANA
 * Fecha: 15/9/2025
 * Hora: 16:44
 * 
 * Para cambiar esta plantilla use Herramientas | Opciones | Codificación | Editar Encabezados Estándar
 */
using System;

namespace dat241_noSeguro
{
	class Program
	{
		public static unsafe void Main(string[] args)
		{
			// para esto se debe de activar el modo de codigo inseguro en las propiedades---> Proyecto---> Opciones de proyecto
			int a, b, c;
			Console.WriteLine("Ejemplo: \n");
			Console.WriteLine("Introduce el valor de a: ");
			a = Convert.ToInt32(Console.ReadLine());
			
			Console.WriteLine("Introduce el valor de b: ");
			b = Convert.ToInt32(Console.ReadLine());
			
			suma(a, b, &c);
			Console.WriteLine("Suma: " + c);
			
			Console.ReadKey(true);
		}
		public static unsafe void suma (int a, int b, int *c){
			*c = a + b;
		}
	}
}

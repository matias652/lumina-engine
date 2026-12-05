package org.lumina.studio

import android.app.Activity
import android.app.AlertDialog
import android.graphics.Color
import android.graphics.Typeface
import android.os.Bundle
import android.text.InputType
import android.view.Gravity
import android.view.View
import android.widget.*
import java.io.File

class MainActivity : Activity() {
    private val bg = Color.rgb(13, 17, 28)
    private val panel = Color.rgb(24, 31, 47)
    private val accent = Color.rgb(112, 160, 255)
    private val muted = Color.rgb(150, 163, 187)
    private lateinit var workspace: File
    private var currentProject: File? = null
    private var currentFile: File? = null
    private var editor: EditText? = null

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        workspace = File(filesDir, "projects").apply { mkdirs() }
        showProjects()
    }

    private fun base() = LinearLayout(this).apply {
        orientation = LinearLayout.VERTICAL
        setPadding(20, 22, 20, 18)
        setBackgroundColor(bg)
    }

    private fun text(value: String, size: Float = 14f, color: Int = Color.WHITE, bold: Boolean = false) =
        TextView(this).apply {
            text = value
            textSize = size
            setTextColor(color)
            if (bold) setTypeface(typeface, Typeface.BOLD)
        }

    private fun button(label: String, action: () -> Unit) = Button(this).apply {
        text = label
        isAllCaps = false
        setOnClickListener { action() }
    }

    private fun showProjects() {
        currentProject = null
        currentFile = null
        val root = base()
        root.addView(text("LUMINA", 13f, accent, true))
        root.addView(text("Studio", 34f, Color.WHITE, true))
        root.addView(text("Tu espacio de desarrollo para Lumina Engine", 14f, muted))
        root.addView(button("+  Nuevo proyecto") { createProject() })
        root.addView(text("MIS PROYECTOS", 12f, muted, true).apply { setPadding(0, 28, 0, 10) })
        val list = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        workspace.listFiles()?.filter { it.isDirectory }?.sortedBy { it.name.lowercase() }?.forEach { project ->
            val item = LinearLayout(this).apply {
                orientation = LinearLayout.VERTICAL
                setPadding(14, 14, 14, 14)
                setBackgroundColor(panel)
                setOnClickListener { openProject(project) }
            }
            item.addView(text(project.name, 18f, Color.WHITE, true))
            val count = project.listFiles()?.size ?: 0
            item.addView(text("Proyecto Lumina · " + count + " archivos", 12f, muted))
            list.addView(item, LinearLayout.LayoutParams(-1, -2).apply { bottomMargin = 10 })
        }
        if (list.childCount == 0) list.addView(text("Todavía no hay proyectos. Crea uno para empezar.", 14f, muted))
        root.addView(ScrollView(this).apply { addView(list) }, LinearLayout.LayoutParams(-1, 0, 1f))
        setContentView(root)
    }

    private fun createProject() {
        val input = EditText(this).apply { hint = "nombre-del-proyecto"; setText("MiPrimerJuego") }
        AlertDialog.Builder(this).setTitle("Nuevo proyecto").setView(input)
            .setNegativeButton("Cancelar", null)
            .setPositiveButton("Crear") { _, _ ->
                val name = input.text.toString().trim().replace(Regex("[^A-Za-z0-9_-]"), "_")
                if (name.isBlank()) return@setPositiveButton
                val project = File(workspace, name)
                if (!project.exists()) {
                    project.mkdirs()
                    File(project, "main.lua").writeText(defaultScript(name))
                    File(project, "lumina.project").writeText("name=" + name + "\nengine=1.0.0\nentry=main.lua\n")
                }
                openProject(project)
            }.show()
    }

    private fun defaultScript(name: String) = "-- " + name + """
    
-- Proyecto inicial de Lumina Engine
function OnUpdate(dt)
    -- Tu lógica de juego comienza aquí
end

function OnRender()
    -- Dibuja tus objetos aquí
end
"""

    private fun openProject(project: File) {
        currentProject = project
        showProjectFiles()
    }

    private fun showProjectFiles() {
        val project = currentProject ?: return
        val root = base()
        root.addView(text("LUMINA STUDIO", 12f, accent, true))
        root.addView(text(project.name, 28f, Color.WHITE, true))
        root.addView(text("Archivos del proyecto", 13f, muted))
        root.addView(button("＋  Nuevo archivo") { createFile(project) })
        project.listFiles()?.filter { it.isFile }?.sortedBy { it.name }?.forEach { file ->
            root.addView(button("▤   " + file.name) { openFile(file) })
        }
        root.addView(View(this), LinearLayout.LayoutParams(1, 0, 1f))
        root.addView(button("←  Mis proyectos") { showProjects() })
        setContentView(root)
    }

    private fun createFile(project: File) {
        val input = EditText(this).apply { hint = "archivo.lua" }
        AlertDialog.Builder(this).setTitle("Crear archivo").setView(input)
            .setNegativeButton("Cancelar", null)
            .setPositiveButton("Crear") { _, _ ->
                var name = input.text.toString().trim()
                if (name.isBlank()) return@setPositiveButton
                if (!name.contains('.')) name += ".lua"
                val safe = name.replace(Regex("[^A-Za-z0-9_.-]"), "_")
                val file = File(project, safe)
                if (!file.exists()) file.writeText("-- " + safe + "\n")
                openFile(file)
            }.show()
    }

    private fun openFile(file: File) {
        currentFile = file
        val root = base()
        val bar = LinearLayout(this).apply { gravity = Gravity.CENTER_VERTICAL }
        bar.addView(text(file.name, 18f, Color.WHITE, true), LinearLayout.LayoutParams(0, -2, 1f))
        bar.addView(button("Guardar") { saveFile() })
        root.addView(bar)
        val code = EditText(this).apply {
            setText(file.readText())
            setTextColor(Color.rgb(220, 229, 245))
            setHintTextColor(muted)
            textSize = 14f
            typeface = Typeface.MONOSPACE
            gravity = Gravity.TOP or Gravity.START
            setPadding(12, 14, 12, 14)
            setBackgroundColor(panel)
            inputType = InputType.TYPE_CLASS_TEXT or InputType.TYPE_TEXT_FLAG_MULTI_LINE or InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS
            isSingleLine = false
            setHorizontallyScrolling(true)
        }
        editor = code
        root.addView(code, LinearLayout.LayoutParams(-1, 0, 1f).apply { topMargin = 12; bottomMargin = 10 })
        root.addView(button("▶  Ejecutar proyecto") { runProject() })
        root.addView(button("←  Archivos") { saveFile(); showProjectFiles() })
        setContentView(root)
    }

    private fun saveFile() {
        val file = currentFile ?: return
        file.writeText(editor?.text?.toString() ?: "")
        Toast.makeText(this, "Guardado: " + file.name, Toast.LENGTH_SHORT).show()
    }

    private fun runProject() {
        saveFile()
        AlertDialog.Builder(this)
            .setTitle("Runtime de Lumina")
            .setMessage("El proyecto está guardado. La ejecución nativa requiere completar el puente Android de SDL3 y el ciclo de vida del motor. No se simulará una ejecución que todavía no está conectada.")
            .setPositiveButton("Entendido", null)
            .show()
    }
}

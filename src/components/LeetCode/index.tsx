import React, { useState } from "react";
import CodeBlock from "@theme/CodeBlock";
import clsx from "clsx";

import styles from "./styles.module.css";

type LeetCodeProps = {
  slug: string;
  title?: string;
  description?: string;
  indication: string;
  solution: string;
  children?: React.ReactNode;
};

export function LeetCodeTable({
  children,
}: {
  children: React.ReactNode;
}): JSX.Element {
  return (
    <div className={styles.wrapper}>
      <table className={styles.table}>
        <thead>
          <tr>
            <th className={styles.colProblem}>Problème</th>
            <th className={styles.colDesc}>Description</th>
            <th className={styles.colActions}></th>
          </tr>
        </thead>
        <tbody>{children}</tbody>
      </table>
    </div>
  );
}

export function LeetCode({
  slug,
  title,
  description,
  indication,
  solution,
  children,
}: LeetCodeProps): JSX.Element {
  const [showIndication, setShowIndication] = useState(false);
  const [showSolution, setShowSolution] = useState(false);

  const label =
    title ??
    slug
      .split("-")
      .map((mot) => mot.charAt(0).toUpperCase() + mot.slice(1))
      .join(" ");

  const file = `${slug.replace(/-/g, "_")}.c`;
  const skeletonUrl = `https://github.com/mpi-informatique/tp-environnement/blob/main/leetcode/${file}`;

  return (
    <>
      <tr>
        <td className={styles.colProblem}>
          <a
            href={`https://leetcode.com/problems/${slug}/`}
            target="_blank"
            rel="noopener noreferrer"
          >
            {label}
          </a>
        </td>
        <td className={styles.colDesc}>{description}</td>
        <td className={styles.colActions}>
          <div className={styles.actions}>
            <a
              href={skeletonUrl}
              target="_blank"
              rel="noopener noreferrer"
              className={styles.btn}
              title={`Ouvrir leetcode/${file} dans tp-environnement`}
            >
              Squelette
            </a>
            <button
              type="button"
              className={clsx(styles.btn, showIndication && styles.btnActive)}
              onClick={() => setShowIndication((v) => !v)}
              aria-expanded={showIndication}
            >
              Indication
            </button>
            <button
              type="button"
              className={clsx(
                styles.btn,
                styles.btnSolution,
                showSolution && styles.btnSolutionActive,
              )}
              onClick={() => setShowSolution((v) => !v)}
              aria-expanded={showSolution}
            >
              Solution
            </button>
          </div>
        </td>
      </tr>
      {showIndication && (
        <tr className={styles.detailRow}>
          <td colSpan={3} className={styles.indicationCell}>
            <strong>Indication :</strong> {indication}
          </td>
        </tr>
      )}
      {showSolution && (
        <tr className={styles.detailRow}>
          <td colSpan={3} className={styles.solutionCell}>
            {children && <div className={styles.recurrence}>{children}</div>}
            <CodeBlock language="c">{solution}</CodeBlock>
          </td>
        </tr>
      )}
    </>
  );
}
